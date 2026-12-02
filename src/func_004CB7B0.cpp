/* compiler: ee-gcc2.96-stl */
/* Constructor of a network object that owns a map<int, int> (SGI STL, memalign allocator): the
   map's default constructor is inlined, with its _Compare() and allocator_type() temporaries. */
#include <stl_tree.h>
#include <stl_map.h>

typedef unsigned char u8;

extern "C" void *func_00575E60(int heap, int size);

template <class T>
class GameAlloc {
public:
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;
    template <class U> struct rebind { typedef GameAlloc<U> other; };
    GameAlloc() throw() {}
    GameAlloc(const GameAlloc &) throw() {}
    template <class U> GameAlloc(const GameAlloc<U> &) throw() {}
    ~GameAlloc() throw() {}
    T *allocate(size_type n, const void * = 0) {
        return n != 0 ? (T *)func_00575E60(0x10, n * sizeof(T)) : 0;
    }
    void deallocate(T *p, size_type n) {
        free(p);
    }
    size_type max_size() const throw() { return size_t(-1) / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};

struct Item { unsigned short flags; };
typedef pair<const int, Item *> Value;
typedef map<int, Item *, less<int>, GameAlloc<Value> > Map;
struct Obj;
struct S;
struct Self { int pad0; S *obj; Map m; int pad18; char x[0x5C]; void *vptr; };
extern char D_00689568[];
extern "C" void func_004CB040(S *self);
extern "C" void func_004CA4D0(S *self, int flags) throw();
extern "C" void func_00574DA8(void *self, int flags);
extern "C" void func_005C1628(void *p) throw();

extern "C" void func_004CB7B0(Self *self, int flags)
{
    self->vptr = D_00689568;
    func_004CB040(self->obj);
    if (self->obj)
        func_004CA4D0(self->obj, 3);
    for (Map::const_iterator it = self->m.begin(); it != self->m.end();)
        free((*it).second);
    self->m.clear();
    func_00574DA8(self->x, 2);
    self->m.~Map();
    if (flags & 1)
        func_005C1628(self);
}
