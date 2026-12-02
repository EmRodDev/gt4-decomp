/* compiler: ee-gcc2.96-as2004 */
struct Backend { char pad[0x7C]; void (*put64)(unsigned char *p, unsigned long v); };
typedef unsigned long u64a __attribute__((aligned(4)));
struct Ctx { int id; char p4[0xC]; u64a stamp; unsigned short f18; char p1A[2]; unsigned short f1C; char p1E[0x3A]; unsigned short f58; char p5A[0x16]; char timer[8]; };
struct Owner { char p0[8]; int id; };
extern "C" unsigned char D_00863778[];
extern "C" Backend *D_0064B4B0;
extern "C" int func_0051E020(void);
extern "C" int func_0051E158(Owner *self, unsigned type, int kind, const void *data, unsigned length, int mark);
extern "C" void func_00520280(unsigned char *a, unsigned char *b, unsigned char *c);
extern "C" int func_00530F88(void);
extern "C" int func_00538F70(unsigned char *p, unsigned v);
extern "C" int func_00539068(unsigned char *p, unsigned v);
extern "C" int func_0053A860(void *t);

extern "C" int func_0051E028(Ctx *ctx, Owner *s)
{
    unsigned char *p = D_00863778;
    unsigned char *base = D_00863778;
    unsigned char v[3];
    int r;
    if (ctx->id != s->id)
        return 2;
    if (func_0051E020() != 0x1D)
        return 0xCB20;
    func_00520280(&v[0], &v[1], &v[2]);
    p[0] = v[0];
    p[1] = v[1];
    p[2] = v[2];
    p += 3;
    func_00538F70(p, ctx->f1C);
    p += 2;
    func_00539068(p, func_00530F88());
    p += 4;
    D_0064B4B0->put64(p, ctx->stamp);
    p += 0x10;
    func_00538F70(p, ctx->f18);
    p += 2;
    func_00538F70(p, ctx->f58);
    r = func_0051E158(s, 0x16, 0xFFFF, base, 0x1D, 1);
    if (r != 0)
        return r;
    func_0053A860(ctx->timer);
    return 0;
}
