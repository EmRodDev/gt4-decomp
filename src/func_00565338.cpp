/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned long long u64;
/* Scheduled-event list kept sorted by time (a BSD TAILQ: next at +0x18, prev = address of the
   previous next pointer at +0x1C). Message type 1 inserts a copy of the body, type 2 removes the
   entry with the body's id. Names are provisional. */
struct Body { int id; int arg; u64 time; };
struct Entry { char pad0[8]; Body body; Entry *next; Entry **prev; };
struct Obj { Entry *first; Entry **last; char pad8[0x54]; int lock; };
struct Msg { int x0; int type; Body body; };
extern "C" Entry *func_00565870(Obj *self);
extern "C" void func_005658B0(Obj *o, Entry *e);
extern "C" void func_005654E0(Obj *o);
extern "C" void func_00578480(int lock);
extern "C" void func_00578500(int lock);

extern "C" int func_00565338(Obj *o, int unused, Msg *m) {
    Body *body = &m->body;
    int type = m->type;
    u64 time = body->time;
    int id = body->id;
    Entry *it;
    if ((unsigned)(type - 1) >= 2) return 0;
    func_00578500(o->lock);
    switch (type) {
    case 1: {
        Entry *e = func_00565870(o);
        e->body = *body;
        Entry *first = o->first;
        if (first == 0) {
            e->next = o->first;
            if (o->first != 0)
                o->first->prev = &e->next;
            else
                o->last = &e->next;
            o->first = e;
            e->prev = &o->first;
        } else {
            for (it = first; it; it = it->next) {
                if (time < it->body.time) {
                    e->prev = it->prev;
                    e->next = it;
                    *it->prev = e;
                    it->prev = &e->next;
                    goto done;
                }
            }
            e->next = 0;
            e->prev = o->last;
            *o->last = e;
            o->last = &e->next;
        }
        break;
    }
    case 2:
        for (it = o->first; it; it = it->next) {
            if (it->body.id == id) {
                if (it->next != 0)
                    it->next->prev = it->prev;
                else
                    o->last = it->prev;
                *it->prev = it->next;
                func_005658B0(o, it);
                break;
            }
        }
        break;
    }
done:
    func_005654E0(o);
    func_00578480(o->lock);
    return 0;
}
