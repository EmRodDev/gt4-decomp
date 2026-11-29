/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spr.h"
typedef unsigned long long u64;
struct Entry { union { u64 value; struct { unsigned int lo, hi; } w; } d; u64 reg; };
struct Header { unsigned int word; };
struct Spr { char pad[0x1f8]; unsigned int *cursor; char pad1[0x102c - 0x1fc]; int count; };
#define SET64(dst, val, addr) do { u64 data = (val); u64 reg = (addr); (dst)->reg = reg; (dst)->d.value = data; } while (0)
extern "C" int func_004A4CF0(Entry *out, Header *h, int x, int y, int w, int ht);

extern "C" void func_004A4DE0(unsigned int base, int psm, int width, int x, int y, int w, int ht, unsigned int src)
{
    Spr *spr = (Spr *)spr_base();
    Header h;
    unsigned int *p;
    int n;
    h.word = ((base >> 6) & 0xFFFF) | (((width >> 6) & 0xFF) << 16) | (psm << 24);
    p = spr->cursor;
    n = func_004A4CF0((Entry *)(p + 4), &h, x, y, w, ht);
    if (n == 0)
        return;
    spr->count += n;
    p[0] = 0x10000006;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x51000006;
    p += 0x18;
    for (;;) {
        int chunk = n < 0x7FF9 ? n : 0x7FF8;
        n -= chunk;
        SET64((Entry *)p, (u64)chunk | (n == 0 ? 0x0800000000008000ULL : 0x8000ULL << 44), 0);
        p += 4;
        p[0] = chunk | 0x30000000;
        p[1] = src & 0x0FFFFFFF;
        p[2] = 0;
        p[3] = chunk | 0x51000000;
        p += 4;
        if (n == 0)
            break;
        p[0] = 0x10000001;
        src += chunk * 16;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0x51000001;
        p += 4;
    }
    spr->cursor = p;
}
