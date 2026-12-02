/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Builds a controller-state packet: refreshes the cached device info, maps the
   button word of the detected pad type to packet bits and adds analog-stick and
   pressure-trigger threshold bits. */
struct Value { short data[87]; };
struct HeaderA { unsigned short len, count, data[38]; };
struct HeaderB { unsigned short len, count; unsigned char n, data[43]; };
struct Info { int type, axisX; int pad08[5]; int axisY, axisZ, extra, buttons; };
struct Self { int pad0; char lock[0x30]; int port; int polls; Info info; };
extern char D_0064CD00[];
extern "C" void func_00576788(void *);
extern "C" void func_005767C0(void *);
extern "C" int func_005554E0(void *owner, int idx, Info *out);
extern "C" void *func_005A48D8(void *, int, unsigned int);
extern short func_0055EF50(HeaderA *p, int i);
extern "C" void func_0055F250(Value *, int, HeaderA *, HeaderB *, void *);
extern "C" unsigned int func_00566460(unsigned int in);
extern "C" int func_005664B0(int in);
extern "C" int func_00566578(unsigned int k);
extern "C" unsigned int func_005665E8(unsigned int in);

static inline void loadAxes(HeaderA *a, Self *s)
{
    a->count = 3;
    a->data[0] = s->info.axisX;
    a->data[1] = s->info.axisY;
    a->data[2] = s->info.axisZ;
}
extern "C" Value func_005666E0(Self *s)
{
    Value result;
    HeaderA a;
    HeaderB b;
    Info info;
    void *lock = s->lock;
    func_00576788(lock);
    int id = 0;
    int state = func_005554E0(D_0064CD00, s->port, &info);
    if (state == 2) {
        info.axisY >>= 8;
        info.axisZ >>= 8;
        info.axisX >>= 2;
        s->info = info;
    } else {
        func_005A48D8(&s->info, 0, sizeof(Info));
    }
    a.count = 0;
    b.count = 0;
    b.n = 0;
    if (state == 0) {
        s->polls = 0;
    } else {
        if (s->polls) b.count = 3;
        s->polls++;
    }
    unsigned int mask = 0;
    switch (s->info.type) {
    case 0x46DC293:
        id = 1;
        mask = 0x10000;
        mask |= func_00566460(s->info.buttons);
    stick:
        loadAxes(&a, s);
        if (func_0055EF50(&a, 0) < -0x1000) mask |= 0x1000000;
        if (func_0055EF50(&a, 0) > 0x1000) mask |= 0x2000000;
        if (func_0055EF50(&a, 1) >= 0x80) mask |= 0x40000000;
        if (func_0055EF50(&a, 2) >= 0x80) mask |= 0x80000000;
        break;
    case 0x46DC294:
        id = 2;
        mask = 0x20000;
        mask |= func_005664B0(s->info.buttons);
        mask |= func_00566578(s->info.extra);
        goto stick;
    case 0x46DC298:
        id = 3;
        mask = 0x40000;
        mask |= func_005665E8(s->info.buttons);
        mask |= func_00566578(s->info.extra);
        loadAxes(&a, s);
        if (func_0055EF50(&a, 1) >= 0x80) mask |= 0x40000000;
        if (func_0055EF50(&a, 2) >= 0x80) mask |= 0x80000000;
        break;
    }
    b.n = 32;
    b.data[0] = mask;
    b.data[1] = mask >> 8;
    b.data[2] = mask >> 16;
    b.data[3] = mask >> 24;
    func_0055F250(&result, id, &a, &b, 0);
    func_005767C0(lock);
    return result;
}
