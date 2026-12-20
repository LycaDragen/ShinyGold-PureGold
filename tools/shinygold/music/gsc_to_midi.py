"""Convert a Gold/Silver/Crystal song (pret/pokecrystal audio/music/*.asm) to a MIDI for mid2agb, plus the
voicegroup it needs: the GB's own two square waves, wave channel and noise, played on the GBA's CGB channels.

usage: gsc_to_midi.py <song.asm> <out.mid> <voicegroup name> <out_voicegroup.inc> [pokecrystal dir]

Used for the POKéGEAR radio channels (Pure Gold). Handles the commands those songs use: tempo, note_type,
octave, note, rest, duty_cycle, stereo_panning, volume_envelope, sound_call/sound_ret, sound_loop (finite loops
are unrolled, the infinite one becomes the song loop), toggle_noise, drum_speed, drum_note. Ignored: volume,
pitch_offset, vibrato, transpose.
"""
import sys, os, re, math
import mido

NOTES = {'C_': 0, 'C#': 1, 'D_': 2, 'D#': 3, 'E_': 4, 'F_': 5, 'F#': 6, 'G_': 7, 'G#': 8, 'A_': 9, 'A#': 10, 'B_': 11}
TPB = 48  # MIDI ticks per quarter = 48 "units" (length * speed); quarter = note length 4 at speed 12
NOISE_KEY = 68  # m4a noise key 68 = NR43 0x24, closest to the GSC snares' 0x22


def parse(path):
    """Return {label: [(cmd, args)]} with local labels expanded to Global.local."""
    blocks, cur, glob = {}, None, None
    for raw in open(path):
        line = raw.split(';')[0].rstrip()
        if not line.strip():
            continue
        m = re.match(r'^(\.?\w+):', line)
        if m:
            name = m.group(1)
            if name.startswith('.'):
                name = glob + name
            else:
                glob = name
            cur = name
            blocks[cur] = []
            continue
        parts = line.strip().split(None, 1)
        cmd = parts[0]
        args = [a.strip() for a in parts[1].split(',')] if len(parts) > 1 else []
        blocks[cur].append((cmd, args))
    # make labels fall through into the next one (a label is just a position)
    order = list(blocks.keys())
    flat, index = [], {}
    for name in order:
        index[name] = len(flat)
        flat.extend(blocks[name])
    return flat, index, order


def resolve(label, current_global):
    return current_global + label if label.startswith('.') else label


def run_channel(flat, index, start, chan_num, max_units):
    """Simulate a channel. Returns (events, loop_start_units, loop_len_units). events: (time, kind, data...)."""
    pc = index[start]
    glob = start.split('.')[0]
    t = 0
    speed, vol, fade = 12, 15, 0
    octave = 4
    duty = 2
    pan = 64
    drum_speed = 12
    tempo = None
    stack = []
    loop_counts = {}
    events = []
    loop_start = None
    loop_pc_time = None
    while t < max_units:
        cmd, args = flat[pc]
        pc += 1
        if cmd == 'tempo':
            events.append((t, 'tempo', int(args[0])))
        elif cmd == 'note_type':
            speed = int(args[0])
            if len(args) > 1:
                vol = int(args[1])
                fade = int(args[2]) if len(args) > 2 else 0
        elif cmd == 'volume_envelope':
            vol, fade = int(args[0]), int(args[1])
        elif cmd == 'octave':
            octave = int(args[0])
        elif cmd == 'duty_cycle':
            duty = int(args[0])
        elif cmd == 'stereo_panning':
            l, r = args[0] == 'TRUE', args[1] == 'TRUE'
            pan = 64 if l == r else (32 if l else 96)
            events.append((t, 'pan', pan))
        elif cmd == 'note':
            length = int(args[1]) * speed
            key = 36 + 12 * (octave - 1) + NOTES[args[0]]
            if chan_num == 3:
                # wave channel: note_type's 2nd value is the output level (1 = 100%, 2 = 50%, 3 = 25%)
                level = {0: 0, 1: 15, 2: 10, 3: 6}.get(vol & 3, 15)
                events.append((t, 'note', key, length, level, ('wave', fade)))
            else:
                events.append((t, 'note', key, length, vol, ('square', duty, fade)))
            t += length
        elif cmd == 'rest':
            t += int(args[0]) * (drum_speed if chan_num == 4 else speed)
        elif cmd == 'drum_speed':
            drum_speed = int(args[0])
        elif cmd == 'drum_note':
            length = int(args[1]) * drum_speed
            inst = int(args[0])
            if inst:
                events.append((t, 'note', NOISE_KEY, min(length, 32), {1: 9, 2: 7, 3: 6}.get(inst, 8), ('noise', 1)))
            t += length
        elif cmd == 'sound_call':
            stack.append((pc, glob))
            target = resolve(args[0], glob)
            glob = target.split('.')[0]
            pc = index[target]
        elif cmd == 'sound_ret':
            pc, glob = stack.pop()
        elif cmd == 'sound_loop':
            count, target = int(args[0]), resolve(args[1], glob)
            if count == 0:
                if loop_start is None:
                    loop_start = index[target]
                    # time at the loop label: find it from the first pass
                    return events, target, t
            key = (pc, target)
            n = loop_counts.get(key, 0) + 1
            if n < count:
                loop_counts[key] = n
                pc = index[target]
            else:
                loop_counts.pop(key, None)
        elif cmd in ('volume', 'pitch_offset', 'vibrato', 'transpose', 'toggle_noise', 'channel_count', 'channel',
                     'pitch_sweep', 'tone', 'sound_jump', 'sound_jump_if', 'set_condition', 'speed'):
            pass
        else:
            raise SystemExit('unhandled command %s' % cmd)
    return events, None, t


def label_time(flat, index, start, chan_num, label):
    """Units from the channel start to the first time execution reaches `label`."""
    # rerun with a marker: insert detection by running until pc hits index[label]
    pc = index[start]
    target_pc = index[label]
    glob = start.split('.')[0]
    t, speed, drum_speed = 0, 12, 12
    stack, loop_counts = [], {}
    while True:
        if pc == target_pc and not stack:
            return t
        cmd, args = flat[pc]
        pc += 1
        if cmd == 'note_type':
            speed = int(args[0])
        elif cmd == 'drum_speed':
            drum_speed = int(args[0])
        elif cmd == 'note':
            t += int(args[1]) * speed
        elif cmd == 'drum_note':
            t += int(args[1]) * drum_speed
        elif cmd == 'rest':
            t += int(args[0]) * (drum_speed if chan_num == 4 else speed)
        elif cmd == 'sound_call':
            stack.append((pc, glob))
            target = resolve(args[0], glob)
            glob = target.split('.')[0]
            pc = index[target]
        elif cmd == 'sound_ret':
            pc, glob = stack.pop()
        elif cmd == 'sound_loop':
            count, target = int(args[0]), resolve(args[1], glob)
            key = (pc, target)
            n = loop_counts.get(key, 0) + 1
            if count and n < count:
                loop_counts[key] = n
                pc = index[target]
            else:
                loop_counts.pop(key, None)


def main():
    asm, out_mid, vg_name, out_vg = sys.argv[1:5]
    flat, index, order = parse(asm)
    song = order[0]
    chans = []
    for cmd, args in flat[index[song]:]:
        if cmd == 'channel':
            chans.append((int(args[0]), args[1]))
        elif cmd not in ('channel_count',):
            break

    # pass 1: intro length and loop length per channel
    info = []
    for num, start in chans:
        ev, loop_label, end_t = run_channel(flat, index, start, num, 10 ** 7)
        if loop_label is None:
            raise SystemExit('channel %d does not loop' % num)
        intro = label_time(flat, index, start, num, loop_label)
        info.append((num, start, intro, end_t - intro))
    loop_start = max(i[2] for i in info)
    loop_len = 1
    for i in info:
        loop_len = loop_len * i[3] // math.gcd(loop_len, i[3])
    if loop_len > 4 * max(i[3] for i in info):
        # channels that never line up (the Ruins of Alph signal): loop on the longest one, the others drift
        loop_len = max(i[3] for i in info)
    total = loop_start + loop_len

    # pass 2: events up to the end of the (common) loop, unrolling each channel's own loop
    voices = {}
    tracks = []
    tempo = 256
    for num, start, intro, length in info:
        # simulate long enough by replaying the loop body: run_channel stops at the infinite loop, so splice
        ev_first, label, end_t = run_channel(flat, index, start, num, 10 ** 7)
        body = [e for e in ev_first if e[0] >= intro]
        events = [e for e in ev_first if e[0] < intro]
        rep = 0
        while True:
            added = False
            for e in body:
                t = e[0] + rep * length
                if t >= total:
                    break
                events.append((t,) + e[1:])
                added = True
            rep += 1
            if intro + rep * length >= total:
                break
        tracks.append((num, events))
        for e in ev_first:
            if e[1] == 'tempo':
                tempo = e[2]

    mid = mido.MidiFile(ticks_per_beat=TPB)
    conductor = mido.MidiTrack()
    mid.tracks.append(conductor)
    us_per_quarter = int(TPB * tempo / 256 / 59.7275 * 1e6)
    conductor.append(mido.MetaMessage('set_tempo', tempo=us_per_quarter, time=0))
    marks = [(loop_start, '['), (total, ']')]
    last = 0
    for t, text in marks:
        conductor.append(mido.MetaMessage('marker', text=text, time=t - last))
        last = t

    for ch_index, (num, events) in enumerate(tracks):
        tr = mido.MidiTrack()
        mid.tracks.append(tr)
        msgs = []  # (time, order, msg)
        cur_prog = None
        for e in events:
            t = e[0]
            if e[1] == 'pan':
                msgs.append((t, 1, mido.Message('control_change', channel=ch_index, control=10, value=e[2])))
            elif e[1] == 'note':
                key, length, vol, voice = e[2], e[3], e[4], e[5]
                vkey = (num,) + voice
                if vkey not in voices:
                    voices[vkey] = len(voices)
                prog = voices[vkey]
                if prog != cur_prog:
                    msgs.append((t, 2, mido.Message('program_change', channel=ch_index, program=prog)))
                    cur_prog = prog
                vel = max(1, min(127, round(vol * 127 / 15)))
                end = min(t + length, total)
                msgs.append((t, 3, mido.Message('note_on', channel=ch_index, note=key, velocity=vel)))
                msgs.append((end, 0, mido.Message('note_off', channel=ch_index, note=key, velocity=0)))
        msgs.append((0, 0, mido.Message('control_change', channel=ch_index, control=7, value=127)))
        msgs.sort(key=lambda m: (m[0], m[1]))
        last = 0
        for t, _, m in msgs:
            tr.append(m.copy(time=t - last))
            last = t
    mid.save(out_mid)

    # voicegroup
    lines = ['%s::' % vg_name]
    for vkey, prog in sorted(voices.items(), key=lambda kv: kv[1]):
        num, kind = vkey[0], vkey[1]
        if kind == 'square':
            duty, fade = vkey[2], vkey[3]
            decay, sustain = (0, 15) if fade == 0 or fade >= 8 else (min(fade, 7), 0)
            if num == 1:
                lines.append('\tvoice_square_1 60, 0, 0, %d, 0, %d, %d, 1' % (duty, decay, sustain))
            else:
                lines.append('\tvoice_square_2 60, 0, %d, 0, %d, %d, 1' % (duty, decay, sustain))
        elif kind == 'wave':
            wave = vkey[2]
            lines.append('\tvoice_programmable_wave 60, 0, ProgrammableWaveData_Gsc%d, 0, 0, 15, 0' % wave)
        else:
            lines.append('\tvoice_noise 60, 0, 0, 0, 1, 0, 0')
    open(out_vg, 'w').write('\n'.join(lines) + '\n')
    print('%s: loop %d..%d units, %d voices, tempo %d' % (os.path.basename(asm), loop_start, total, len(voices), tempo))


if __name__ == '__main__':
    main()
