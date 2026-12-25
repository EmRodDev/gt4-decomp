/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 102 of 130 instructions differ (strict clean form). Not part of the build.
 * D447 ruling: the flag word fl = (s->flags4A | 6) & 0xffef is read right before set64(p + 12),
 * after the set64(p + 4) / set32(p + 8) packet stores, as retail does (lhu 0x4A at 004A6384
 * after the stores at 004A631C-004A6360). The earlier 99 form (work/r411/clean_004A6290_99.cpp)
 * read it before set64(p + 4): a load moved ahead of possibly-aliasing stores, retracted. The
 * do { } while (0) steering form (12) that this file held before is rejected (D87).
 *
 * Scratchpad GIF packet for a strip copy, the strip version of the matched func_004A6140 (same Spr
 * struct and SET32/SET64 macros): x0/x1 swapped into order, one pair of quads per 64-pixel column
 * plus a closing pair, with a DMA header when the quad count is non-zero. Retail details: the tag
 * constant is written (n * 2 + 4) | 0x8000 | 1 << 60, the closing quad stores its register word
 * first, a is built before b and w is shifted before h, and the p + 12 quad pointer is declared
 * before the p + 16 cursor with the flag value as a u64 local between them.
 * Left: in the DMA header the qwc value and the 0x50000000 constant take v1/a0 the other way round
 * (9 rows; all 120 orders of the header statements were tried earlier), and retail stores the zero
 * register word of the p + 12 quad before the flag ori/andi (3 rows; explicit stores give 43). */
#include "spr.h"
typedef unsigned int u32;
typedef unsigned long long u64;
struct Quad { u32 w0; u32 w4; u64 reg; };
struct Spr {
    char p0[7]; unsigned char halfHeight; char p8[0x4A - 8]; unsigned short flags4A; char p4C[0x1F8 - 0x4C];
    char *cur; char p1FC[0x248 - 0x1FC]; u32 u248; char p24C[0x26C - 0x24C];
    unsigned short x26C; unsigned short y26E; char p270[0x288 - 0x270];
    int offX; int offY; char p290[0xC20 - 0x290]; u32 uC20;
};
extern "C" void func_0049FE28() throw();
static inline void set64(Quad *q, u64 data, u64 reg) { *(u64 *)q = data; q->reg = reg; }
static inline void set32(Quad *q, u32 low, u32 high, u64 reg) { q->w0 = low; q->w4 = high; q->reg = reg; }
extern "C" void func_004A6290(int x0, int w, int x1, int h) {
    func_0049FE28();
    if (x1 < x0) { int t = x0; x0 = x1; x1 = t; }
    int n = ((x1 - 1) >> 6) - (x0 >> 6);
    x1 <<= 4;
    x0 <<= 4;
    Spr *s = (Spr *)spr_base();
    u32 *p = (u32 *)s->cur;
    if (n * 2 + 5 != 0) {
        p[0] = (n * 2 + 5) | 0x10000000;
        p[1] = 0;
        p[2] = 0x11000000;
        p[3] = (n * 2 + 5) | 0x50000000;
        s->cur += n * 32 + 0x60;
    }
    set64((Quad *)(p + 4), (n * 2 + 4) | 0x8000 | 0x1000000000000000ULL, 0xE);
    set32((Quad *)(p + 8), s->uC20, 0x3f800000, 1);
    u64 fl = (s->flags4A | 6) & 0xffef;
    set64((Quad *)(p + 12), fl, 0);
    Quad *o = (Quad *)(p + 16);
    int shift = s->halfHeight ? 3 : 4;
    w <<= shift;
    h <<= shift;
    u32 y = s->y26E + s->offY * 16;
    u32 lx = s->x26C + s->offX * 16;
    u32 a = (y + w) << 16 | lx;
    u32 b = (y + h) << 16 | lx;
    u32 g = s->u248;
    while (n--) {
        u32 nx = (x0 + 0x400) & ~0x3F0;
        set32(o++, a + x0, g, 0xC);
        set32(o++, b + nx, g, 4);
        x0 = nx;
    }
    set32(o++, a + x0, g, 0xC);
    set32(o, b + x1, g, 4);
}
