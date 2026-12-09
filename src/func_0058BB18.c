/* compiler: ee-gcc2.9-991111 */
/* SDK exception reporter (Sony SDK code built with ee-gcc 2.9): prints the faulting address
   against the loaded module list (or, without one, against the main program's text range),
   the current thread's id and priority, the cause register and the 31 saved general registers
   by name, then hangs. The module lookup is handed the thread pointer before it is read from
   the frame: the original passes an uninitialised value there (the retail code reads $s1
   before setting it). */
struct Module { int f0; const char *name; int size; int base; };
struct Area { int f0; int f4; int size; int base; };
struct Thread { char pad[0x10]; int id; unsigned short prio; };
struct Frame {
    int pad0[4];
    unsigned int gpr[31][4];    /* 0x10: $at..$ra as quadwords, words low to high */
};
extern int D_00657A80;          /* module list available */
extern char D_006CEFE0[], D_006CF010[], D_006CF038[], D_006CF068[], D_006CF090[], D_006CF0B0[];
extern char D_006CF0F0[], D_006CF108[], D_006CF298[], D_006CF2C0[];
extern const char *D_006CF118[];    /* register names, [0] = "zero" */
extern void func_005B0750(const char *fmt, ...);
extern struct Module *func_005859F8(struct Thread *th);
extern struct Area *func_00584380(int id);

void func_0058BB18(struct Frame *f)
{
    struct Thread *th;
    struct Module *m;
    struct Area *a;
    unsigned int epc;
    int i;
    unsigned int (*r)[4];

    func_005B0750(D_006CEFE0);
    epc = f->gpr[30][0];
    if (D_00657A80 != 0) {
        m = func_005859F8(th);
        if (m != 0) {
            if (m->name != 0)
                func_005B0750(D_006CF010, epc, m->name, m->base);
            else
                func_005B0750(D_006CF038, epc, m->base);
        } else {
            a = func_00584380(0);
            if (epc < a->base || epc >= a->base + a->size)
                func_005B0750(D_006CF068, epc);
            else
                func_005B0750(D_006CF090, epc);
        }
    } else {
        func_005B0750(D_006CF0B0, epc);
    }
    th = (struct Thread *)f->gpr[1][0];
    func_005B0750(D_006CF0F0, th->id, th->prio);
    func_005B0750(D_006CF108, f->gpr[2][0]);
    r = f->gpr;
    for (i = 1; i < 32; i++) {
        func_005B0750(D_006CF298, D_006CF118[i], (*r)[3], (*r)[2], (*r)[1], (*r)[0]);
        r++;
    }
    func_005B0750(D_006CF2C0);
    for (;;)
        ;
}
