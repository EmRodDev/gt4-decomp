/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spr.h"
typedef unsigned long long u64;
struct Entry { union { u64 value; struct { unsigned int lo, hi; } w; } d; u64 reg; };
struct Header { unsigned int word; };
struct Spr { char pad[0x1fc]; char *back; char pad1[0x208 - 0x200]; unsigned int *link; char pad2[0x1030 - 0x20c]; int count; };
#define SET64(dst, val, addr) do { u64 data = (val); u64 reg = (addr); (dst)->reg = reg; (dst)->d.value = data; } while (0)
extern "C" int func_004A4CF0(Entry *out, Header *h, int x, int y, int w, int ht);

extern "C" void func_004A4F48(unsigned int base, int psm, int width, int x, int y, int w, int ht, unsigned int src)
{
    Spr *spr = (Spr *)spr_base();
    Header h;
    h.word = ((base >> 6) & 0xFFFF) | (((width >> 6) & 0xFF) << 16) | (psm << 24);
    char *p = spr->back;
    char *q = p - 0x90;
    int n = func_004A4CF0((Entry *)(p - 0x80), &h, x, y, w, ht);
    if (n == 0)
        return;
    spr->back = q;
    spr->count += n;
    *spr->link = (unsigned int)q & 0x0FFFFFFF;
    *(unsigned int *)q = 0x10000006;
    q = p - 0x30;
    for (;;) {
        int chunk = n < 0x7FF9 ? n : 0x7FF8;
        n -= chunk;
        SET64((Entry *)q, (u64)chunk | (n == 0 ? 0x0800000000008000ULL : 0x8000ULL << 44), 0);
        q += 0x10;
        ((unsigned int *)q)[0] = chunk | 0x30000000;
        ((unsigned int *)q)[1] = src & 0x0FFFFFFF;
        q += 0x10;
        unsigned int *link = (unsigned int *)q + 1;
        *(unsigned int *)q = 0x20000000;
        src += chunk * 16;
        spr->link = link;
        if (n == 0)
            break;
        char *b = spr->back;
        spr->back = b - 0x40;
        q = spr->back;
        *link = (unsigned int)q & 0x0FFFFFFF;
        *(unsigned int *)q = 0x10000001;
        q = b - 0x30;
    }
}
