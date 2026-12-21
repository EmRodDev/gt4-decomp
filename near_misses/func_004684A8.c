/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 7 of 121 instructions differ. Not part of the build.
 * Rebuilt by hand from the retail asm. Everything up to the found arm matches; the dead `li 3`
 * comes from the plain `amount /= 3` / `rear /= 3` (the rear divide after the front store).
 * Left (oracle CERTIFICATE, allocation only, distance 3, all on the front store's line): retail
 * computes level + amount into amount's register ($t1, level in $a1, address in $v1); here the
 * sum is tied to the dying level temp ($v0) and the address takes $a1. */
/* Maps the speed t onto 0..1 between two thresholds (mode picks the upper one), passes it to
 * func_00468478, then bumps the sub-object's level for the current slot: by 0x1000 when no flag
 * is set (or the virtual check fails), else by 0x1000/3 front and 0x2000/3 rear, saturating
 * at 0xFFFF. */
typedef unsigned short u16;
typedef struct VE { short delta; short pad; int (*fn)(void *); } VE;
typedef struct Eng { char pad[0xF8A0]; int players; char padF8A4[0x10140 - 0xF8A4]; VE *vt; } Eng;
typedef struct Sub { u16 level[32]; } Sub;
typedef struct Self { char pad0[4]; Eng *eng; char pad8[0x5C - 8]; signed char flags[8]; char pad64[0x8C - 0x64]; Sub sub; } Self;

extern void func_00468478(Self *s, float x, int mode);
extern int func_00468458(Self *s);

void func_004684A8(Self *s, int mode, float t)
{
    float lo, hi, x;
    int found;
    unsigned int i;
    Eng *e;
    VE *ve;
    int idx;
    Sub *sub;
    int amount;

    if (mode == 0) {
        lo = 16.666665f;
        hi = 61.111107f;
    } else {
        lo = 16.666665f;
        hi = 72.222214f;
    }
    x = (t - lo) * (1.0f / (hi - lo));
    if (x < 0.0f)
        x = 0.0f;
    else if (x > 1.0f)
        x = 1.0f;
    func_00468478(s, x, mode);
    found = 0;
    e = s->eng;
    ve = e->vt + 6;
    if (ve->fn((char *)e + ve->delta) == 0 && e->players >= 2) {
        for (i = 0; i < 8; i++) {
            if (s->flags[i]) {
                found = 1;
                break;
            }
        }
    }
    sub = &s->sub;
    idx = func_00468458(s) / 2;
    amount = 0x1000;
    if (!found) {
        amount += sub->level[idx + 24];
        if (amount > 0xFFFF)
            amount = 0xFFFF;
        sub->level[idx + 24] = amount;
    } else {
        int rear = 0x2000;
        amount /= 3;
        sub->level[idx + 24] = amount + sub->level[idx + 24] > 0xFFFF ? 0xFFFF : amount + sub->level[idx + 24];
        rear /= 3;
        amount = sub->level[idx + 28] + rear;
        if (amount > 0xFFFF)
            amount = 0xFFFF;
        sub->level[idx + 28] = amount;
    }
}
