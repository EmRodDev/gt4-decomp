/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spr.h"
typedef unsigned int u32;
typedef unsigned long long u64;
struct Entry { union { u64 value; struct { unsigned int lo, hi; } w; } d; u64 reg; };
struct Header { unsigned int word; };
struct Spr { char pad[0x1f8]; u32 *cur; char pad1[0x220 - 0x1fc]; u32 f220, f224; };
extern "C" void func_004AAFF0(char *p);
extern "C" int func_004A1F60(Spr *s, int mode);
extern "C" u32 *func_004A1FA8(Spr *c, u32 mode);
extern "C" int func_004ABB88(Entry *out, Header *h, int x, int y, int w, int ht);

extern "C" void func_004A5178(u32 base, int psm, int width, int x, int y, int w, int ht, u32 src)
{
    Spr *s = (Spr *)spr_base();
    Header h;
    func_004AAFF0((char *)s);
    width += 63;
    base >>= 6;
    func_004A1F60(s, 0x40000);
    func_004A1FA8(s, 0x40000);
    h.word = (base & 0xFFFF) | (((width >> 6) & 0xFF) << 16) | (psm << 24);
    u32 *p = s->cur;
    p[0] = 0x90000006;
    p[3] = 0x51000006;
    p[1] = 0;
    p[2] = 0x13000000;
    p += 4;
    int n = func_004ABB88((Entry *)p, &h, x, y, w, ht);
    p += 24;
    if (n > 0xFFF8) {
        int lim = 0xFFF8;
        u32 top = 0x70000000;
        do {
            p[1] = (src & top) == top ? (src & 0x0FFFFFFF) | 0x80000000 : src & 0x0FFFFFFF;
            n -= lim;
            p[0] = lim;
            p[2] = 1;
            p[3] = 0;
            src += 0xFFF80;
            p += 4;
        } while (n > lim);
    }
    u32 a = src;
    p[0] = n;
    int spr = (a & 0x70000000) == 0x70000000;
    a &= 0x0FFFFFFF;
    if (spr)
        a |= 0x80000000;
    p[1] = a;
    p[2] = s->f220;
    p[3] = s->f224;
    p += 4;
    s->cur = p;
}
