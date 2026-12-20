import mido,sys,json,collections
src,dst=sys.argv[1],sys.argv[2]; opt=json.loads(sys.argv[3]) if len(sys.argv)>3 else {}
m=mido.MidiFile(src); drop=set(opt.get('drop',[])); PM={int(k):v for k,v in opt.get('prog',{}).items()}
free=[c for c in range(16) if c!=9]; out=mido.MidiFile(type=1,ticks_per_beat=m.ticks_per_beat); info=[]; dn=collections.Counter(); progs_all=set()
for ti,t in enumerate(m.tracks):
    chs={x.channel for x in t if x.type=='note_on' and x.velocity}
    if not chs: out.tracks.append(mido.MidiTrack([x for x in t if x.is_meta])); continue
    if ti in drop: continue
    drum = 9 in chs
    ch = 9 if drum else free.pop(0)
    nt=mido.MidiTrack(); ps=[]
    for x in t:
        if x.is_meta: nt.append(x); continue
        if x.type=='control_change' and x.control in (0,32): continue
        if hasattr(x,'channel'): x=x.copy(channel=ch)
        if x.type=='program_change':
            p=0 if drum else PM.get(x.program,(127 if x.program==0 else x.program)); x=x.copy(program=p); ps.append(p); progs_all.add(p)
        if drum and x.type=='note_on' and x.velocity: dn[x.note]+=1
        nt.append(x)
    if not ps:
        nt.insert(0,mido.Message('program_change',channel=ch,program=0 if drum else 127)); progs_all.add(0 if drum else 127)
    out.tracks.append(nt); info.append((ti,'DRUM' if drum else ch,ps[:4]))
out.save(dst); print(info,'drumnotes',sorted(dn),'progs',sorted(progs_all))
