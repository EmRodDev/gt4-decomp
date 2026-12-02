struct Pool;
struct Obj { int p0; void *p4; int p8; void *tab[64]; void *p10C; };
extern "C" int func_005412E8(Pool *p, void **h) throw();

extern "C" int func_00542310(Pool *pool, Obj *o0)
{
    Obj *p = o0;
    Obj *o = p;
    if (p) {
        unsigned i;
        if (p->p4) {
            func_005412E8(pool, &p->p4);
            p = o;
        }
        for (i = 0; i < 64; i++) {
            if (p->tab[i]) {
                func_005412E8(pool, &p->tab[i]);
                p = o;
            }
        }
        if (p->p10C)
            func_005412E8(pool, &p->p10C);
        func_005412E8(pool, (void **)&o);
    }
    return 0;
}
