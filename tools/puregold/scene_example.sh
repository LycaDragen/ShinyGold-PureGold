# usage: scene NAME MAP X Y "FLAGS" "KEYS(lines separated by ;)" NPRESS
cd /tmp/sgt6
sed -i "s/^#define TESTMAP .*/#define TESTMAP $2/;s/^#define TESTX .*/#define TESTX $3/;s/^#define TESTY .*/#define TESTY $4/" src/new_game.c
sed -i '/^#define TESTFLAGS/d' src/new_game.c
sed -i "1i #define TESTFLAGS $5" src/new_game.c
make -j8 >/tmp/bt.log 2>&1 || { grep -m3 error /tmp/bt.log; exit 1; }
cp pokefirered.gba /tmp/emu/s.gba
cd /tmp/emu
{ printf "400 -\n3 S\n200 -\n3 S\n200 -\n3 A\n500 -\n"; echo "$6" | tr ';' '\n'; printf "shot s0.ppm\n"; for i in $(seq 1 $7); do printf "3 A\n30 -\nshot s$i.ppm\n"; done; } > s.txt
timeout 400 ./run s.gba s.txt >/dev/null 2>&1
python3 - "$1" "$7" <<'P'
import sys
from PIL import Image
n=int(sys.argv[2])+1; cols=6; rows=4
W=Image.new('RGB',(240*cols,160*rows))
idx=list(range(0,n,max(1,n//18)))[:18]+[n-1]
for k,i in enumerate(idx): W.paste(Image.open('/tmp/emu/s%d.ppm'%i),((k%cols)*240,(k//cols)*160))
W.save('/tmp/kg2/%s.png'%sys.argv[1])
P
