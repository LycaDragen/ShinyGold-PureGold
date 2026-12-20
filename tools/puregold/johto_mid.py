import mido,sys,json
# usage: src dst cfg.json   cfg: L, E, drums[list], prog{map}, per{"ch,prog":prog}, drumnote{map}, drop[list of chans]
src,dst=sys.argv[1],sys.argv[2]; cfg=json.loads(sys.argv[3])
L,E=cfg['L'],cfg['E']; drums=set(cfg['drums']); pm={int(k):v for k,v in cfg.get('prog',{}).items()}
per={tuple(map(int,k.split(','))):v for k,v in cfg.get('per',{}).items()}
dn={int(k):v for k,v in cfg.get('drumnote',{}).items()}
m=mido.MidiFile(src)
# collect all events with absolute ticks
allev=[]; prio=[]
import re as _re
for t in m.tracks:
    tk=0; chs=[y.channel for y in t if hasattr(y,'channel')]
    for x in t:
        tk+=x.time; allev.append((tk,x))
        if cfg.get('prio') and x.is_meta and x.type=='text' and chs:
            mm=_re.match(r'Unknown: C6\((\d+)\)',x.text)
            if mm: prio.append((tk,chs[0],int(mm.group(1))))
allev.sort(key=lambda e:e[0])
meta=[(tk,x) for tk,x in allev if x.is_meta and x.type in('set_tempo',)]
chev={}
vol={};expr={}; rpn={}
for tk,x in allev:
    if x.is_meta or not hasattr(x,"channel"): continue
    ch=x.channel
    if x.type=='control_change':
        if ch in drums:
            if x.control==7: vol[ch]=x.value
            if x.control==11: expr[ch]=x.value
            continue
        if x.control in(101,100): rpn[(ch,x.control)]=x.value; continue
        if x.control==6:
            if rpn.get((ch,101),0)==0 and rpn.get((ch,100),0)==0: chev.setdefault(ch,[]).append((tk,x.copy(control=20)))
            continue
        if x.control in(0,32,38,98,99): continue
        if x.control not in(1,7,10,11): continue
        if x.control==1: x=x.copy(value=min(12,round(x.value/8)))
        chev.setdefault(ch,[]).append((tk,x)); continue
    if ch in drums:
        if x.type in('note_on','note_off'):
            n=dn.get(x.note,x.note); v=x.velocity
            if x.type=='note_on' and v:
                v=max(1,round(v*vol.get(ch,100)*expr.get(ch,127)/(127*127)))
            chev.setdefault(9,[]).append((tk,mido.Message(x.type,channel=9,note=n,velocity=v)))
        continue
    if x.type=='program_change':
        x=x.copy(program=per.get((ch,x.program),pm.get(x.program,x.program)))
        if x.program==0: x=x.copy(program=1)
    if x.type in('note_on','note_off','program_change','pitchwheel'): chev.setdefault(ch,[]).append((tk,x))
for tk,ch,v in prio:
    if ch in drums: continue
    chev.setdefault(ch,[]).append((tk,mido.Message('control_change',channel=ch,control=33,value=v)))
if 9 in chev:
    chev[9]=[(0,mido.Message('program_change',channel=9,program=0)),(0,mido.Message('control_change',channel=9,control=7,value=cfg.get('drumvol',110))),(0,mido.Message('control_change',channel=9,control=10,value=64))]+([(0,mido.Message('control_change',channel=9,control=33,value=cfg['drumprio']))] if 'drumprio' in cfg else [])+chev[9]
out=mido.MidiFile(type=1,ticks_per_beat=m.ticks_per_beat)
t0=[(tk,x) for tk,x in meta if tk<E]+[(L,mido.MetaMessage('marker',text='[')),(E,mido.MetaMessage('marker',text=']'))]
tracks=[t0]
for ch in sorted(chev):
    evs=sorted(chev[ch],key=lambda e:e[0])
    # state at L
    st={}
    for tk,x in evs:
        if tk>L: break
        if x.type=='program_change': st['p']=x
        elif x.type=='control_change': st[x.control]=x
        elif x.type=='pitchwheel': st['pw']=x
    extra=[(L,x.copy()) for x in st.values()]
    keep=[];on={}
    for tk,x in sorted(evs+extra,key=lambda e:(e[0], 0 if (e[1].type=='note_off' or (e[1].type=='note_on' and e[1].velocity==0)) else 1)):
        if x.type=='note_on' and x.velocity:
            if tk>=E: continue
            # a note crossing L would hang over the loop; clip at L
            on[(x.note)]=on.get(x.note,0)+1; keep.append([tk,x])
        elif x.type in('note_on','note_off'):
            if on.get(x.note,0)==0: continue
            on[x.note]-=1; keep.append([min(tk,E),x])
        else:
            if tk>=E: continue
            keep.append([tk,x])
    # clip notes crossing the loop start L (end them at L) so the loop doesn't double them
    tracks.append([tuple(e) for e in keep])
res=[]
for evs in tracks:
    evs=sorted(evs,key=lambda e:e[0])
    nt=mido.MidiTrack(); prev=0
    for tk,x in evs: nt.append(x.copy(time=tk-prev)); prev=tk
    nt.append(mido.MetaMessage('end_of_track',time=max(0,E-prev)))
    res.append(nt)
out.tracks=res; out.save(dst)
print('saved',dst,'tracks',len(res),'chans',sorted(chev))
