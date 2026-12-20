import sys, zlib
def enc(n):
    out = bytearray()
    while True:
        x = n & 0x7f; n >>= 7
        if n == 0: out.append(0x80 | x); return out
        out.append(x); n -= 1
def signed(n): return enc((abs(n) << 1) | (1 if n < 0 else 0))

def make(src, tgt):
    K = 16
    idx = {}
    for p in range(0, len(src) - K + 1, K):
        idx.setdefault(src[p:p+K], p)
    out = bytearray(b'BPS1') + enc(len(src)) + enc(len(tgt)) + enc(0)
    i = 0; n = len(tgt); pend = bytearray(); spos = 0
    def flush():
        nonlocal pend
        if pend:
            out.extend(enc(((len(pend) - 1) << 2) | 1)); out.extend(pend); pend = bytearray()
    while i < n:
        # SourceRead: same offset
        if i < len(src) and src[i] == tgt[i]:
            j = i
            while j < n and j < len(src) and src[j] == tgt[j]: j += 1
            if j - i >= 4:
                flush(); out.extend(enc(((j - i - 1) << 2) | 0)); i = j; continue
        s = idx.get(tgt[i:i+K])
        if s is not None and i + K <= n:
            # extend forward
            j = 0
            while i + j < n and s + j < len(src) and src[s + j] == tgt[i + j]: j += 1
            flush()
            out.extend(enc(((j - 1) << 2) | 2)); out.extend(signed(s - spos)); spos = s + j; i += j; continue
        pend.append(tgt[i]); i += 1
    flush()
    out += zlib.crc32(src).to_bytes(4, 'little') + zlib.crc32(tgt).to_bytes(4, 'little')
    out += zlib.crc32(out).to_bytes(4, 'little')
    return bytes(out)

def dec_num(b, p):
    data = 0; shift = 1
    while True:
        x = b[p]; p += 1
        data += (x & 0x7f) * shift
        if x & 0x80: return data, p
        shift <<= 7; data += shift

def apply(src, patch):
    assert patch[:4] == b'BPS1'
    p = 4
    ss, p = dec_num(patch, p); ts, p = dec_num(patch, p); ms, p = dec_num(patch, p); p += ms
    tgt = bytearray(ts); o = 0; sr = 0; tr = 0
    end = len(patch) - 12
    while p < end:
        d, p = dec_num(patch, p); a = d & 3; L = (d >> 2) + 1
        if a == 0: tgt[o:o+L] = src[o:o+L]; o += L
        elif a == 1: tgt[o:o+L] = patch[p:p+L]; p += L; o += L
        elif a == 2:
            x, p = dec_num(patch, p); sr += (-1 if x & 1 else 1) * (x >> 1)
            tgt[o:o+L] = src[sr:sr+L]; sr += L; o += L
        else:
            x, p = dec_num(patch, p); tr += (-1 if x & 1 else 1) * (x >> 1)
            for k in range(L): tgt[o] = tgt[tr]; o += 1; tr += 1
    assert zlib.crc32(patch[:-4]) == int.from_bytes(patch[-4:], 'little')
    return bytes(tgt)

if __name__ == '__main__':
    srcp, tgtp, outp = sys.argv[1:4]
    src = open(srcp, 'rb').read(); tgt = open(tgtp, 'rb').read()
    pt = make(src, tgt)
    open(outp, 'wb').write(pt)
    assert apply(src, pt) == tgt
    print('ok', len(pt))
