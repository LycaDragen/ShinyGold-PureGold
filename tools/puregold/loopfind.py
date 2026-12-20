import mido,sys,collections
m=mido.MidiFile(sys.argv[1]); E=int(sys.argv[2]); q=int(sys.argv[3]); W=int(sys.argv[4])
grid=collections.defaultdict(set)
for t in m.tracks:
    tick=0
    for x in t:
        tick+=x.time
        if not x.is_meta and x.type=='note_on' and x.velocity and x.channel!=9: grid[tick//q].add((x.channel,x.note))
def sim(a,b,w):
    s=0;n=0
    for i in range(w):
        A=grid.get(a+i,set());B=grid.get(b+i,set())
        if A or B: n+=1; s+=len(A&B)/len(A|B)
    return s/max(n,1)
Eq=E//q; Wq=W//q
res=[]
for L in range(Wq, Eq-Wq):
    res.append((round(sim(L-Wq,Eq-Wq,Wq),3), round(sim(L,Eq,Wq) ,3), L*q))
res.sort(reverse=True)
for r in res[:12]: print(r)
