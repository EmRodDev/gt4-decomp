/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Seq {
    char pad[0x30];
    int criterion;
};

struct Req {
    int m0;
    int pad4[6];
    int owner;
    int pad20[2];
    int channel;
    int value;
    unsigned int flags;
    int pad34[3];
};

struct Section { int depth; int previouslyEnabled; };

extern struct Section D_00655340;
extern "C" void func_0055CF28(void *, int);
extern "C" void func_00576100(struct Section *s);
extern "C" void func_00576140(struct Section *s);
extern "C" int func_0055CFE8(struct Req *r, long long id);
extern "C" int func_0055D148(struct Req *r, int filtered);
extern void func_0055D688(int f, int flag);
extern "C" void func_0055C9A0(int t, struct Req *f, void (*cb)(void *, int), int arg, void (*post)(int));

extern "C" void func_0055AA28(struct Seq *s, long long id, int channel, int value, int filtered)
{
    struct Req r;
    func_0055CFE8(&r, id);
    r.owner = s->criterion;
    r.channel = channel;
    r.value = value;
    r.flags |= 0xC8;
    func_00576100(&D_00655340);
    if (filtered) {
        int o = func_0055D148(&r, 0);
        if (o != 0)
            func_0055D688(o, 0);
    } else {
        func_0055C9A0(r.m0, &r, func_0055CF28, 0, 0);
    }
    func_00576140(&D_00655340);
}
