/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Seq {
    char p0[0x28]; long long id; int f30; char p34[0x10]; int f44; char p48[4]; float f4C;
    int f50; unsigned char *base; unsigned char *pc; char p5C[0xC]; int f68;
};
struct Req {
    int m0; int pad4[6]; int owner; int pad20[2]; int channel; int value; unsigned int flags; int pad34[3];
};
extern "C" unsigned long long func_0055A810(Seq *s);
extern "C" void func_0055C9A0(int t, Req *f, void (*cb)(void), int arg, void (*post)(int));
extern "C" void func_0055CFE8(Req *r, long long id);
extern "C" void func_0055D200(Req *r, int a, int b);
extern "C" void func_0055D240(Req *r, int a, int b);
extern "C" void func_0055D280(Req *r, int a, int b);
extern "C" void func_0055CEE8(void);
extern "C" void func_0055CF08(void);

extern "C" void func_0055AF48(Seq *s)
{
    Req r;
    unsigned int cmd = *s->pc++;
    int d1 = *s->pc++;
    int d2 = *s->pc++;
    int d3 = *s->pc++;
    if (cmd == 0x60) {
        int off = (d2 << 8) | d1;
        if (d3) {
            if (s->f50 == d3) {
                s->f50 = 0;
                return;
            }
            s->f50++;
        }
        s->f44 = 0;
        s->f68 = 1;
        s->f4C = 0.0f;
        float t = func_0055A810(s);
        s->pc = s->base + off;
        s->f4C += t;
        return;
    }
    if (cmd < 3) {
        func_0055CFE8(&r, s->id);
        r.channel = d2;
        r.value = d3;
        r.flags |= 0xC0;
        if (cmd == 1)
            func_0055C9A0(r.m0, &r, func_0055CEE8, d1, 0);
        else
            func_0055C9A0(r.m0, &r, func_0055CF08, d1, 0);
        return;
    }
    func_0055CFE8(&r, s->id);
    int d4 = *s->pc++;
    int t = d1 * 1000 / 15;
    r.owner = s->f30;
    r.channel = d3;
    r.value = d4;
    r.flags |= 0xC8;
    switch (cmd) {
    case 7:
        func_0055D280(&r, t, d2);
        break;
    case 10:
        func_0055D200(&r, t, d2);
        break;
    default:
        func_0055D240(&r, t, (signed char)d2 * 1200000 / 1000000);
        break;
    }
}
