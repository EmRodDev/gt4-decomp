/* compiler: ee-gcc2.96-stl */
#include <stl_algobase.h>
#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <stl_vector.h>

typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;
extern "C" void func_00575DA0(int p) throw();
extern "C" void *func_00575E60(int heap, int size);

template <class T>
class PlainAlloc40 {
public:
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;
    template <class U> struct rebind { typedef PlainAlloc40<U> other; };
    PlainAlloc40() throw() {}
    PlainAlloc40(const PlainAlloc40 &) throw() {}
    template <class U> PlainAlloc40(const PlainAlloc40<U> &) throw() {}
    ~PlainAlloc40() throw() {}
    T *allocate(size_type n, const void * = 0) {
        return n == 0 ? 0 : (T *)func_00575E60(0x40, n * sizeof(T));
    }
    void deallocate(T *p, size_type n) {
        func_00575DA0((int)p);
    }
    size_type max_size() const throw() { return size_t(-1) / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};


struct Result { int value; };
static inline int status(const Result *const x) { return x->value; }
typedef vector<char, PlainAlloc40<char> > Buf;
struct Strm;
struct Slot;
extern "C" Result func_001D42E0(Buf *, Strm *, const char *) throw();
extern "C" const char *func_001D4500(void) throw();
extern "C" int func_0057F238(const char *, const char *) throw();
extern "C" int func_0057DA20(char *, const char *, ...);
extern "C" Slot *func_00430D20(void *self, const char *name);
extern "C" int func_00430C50(Slot *slot);
extern "C" int func_00430A58(Slot *slot, int want, unsigned char val);
extern char *D_00622F4C;
extern char D_0068BB20[];

/* Checks the saved licence results (US layout: two 8-entry flag tables; other regions: 48
   records, the first 6 / 25 of which make up each group) and, for each fully passed group,
   unlocks its 16 tests ("l0b%04d" for group 0, "l0a%04d" for group 1). Returns 6 when neither
   group is complete, or func_001D42E0's error. */
extern "C" int func_001D4698(Strm *st) {
    Buf v;
    Result res = func_001D42E0(&v, st, func_001D4500());
    if (status(&res)) return res.value;
    int group0 = 1;
    int group1 = 1;
    if (func_0057F238(D_0068BB20, "us") == 0) {
        char *data = v.begin();
        int regionSize = 0x204;
        int entrySize = 0x44;
        int off = ~*(int *)(data + 0x70) * regionSize + 0x170;
        off += ~*(int *)(data + 0x74) * entrySize;
        for (int g = 0; g < 2; g++) {
            for (int k = 7; k >= 0; k--) {
                if ((signed char)~data[off] < 0) {
                    if (g == 0)
                        group0 = 0;
                    else
                        group1 = 0;
                }
                off += 0x154;
            }
        }
    } else {
        int base = func_0057F238(D_0068BB20, "uk") != 0 ? 0x34 : 0x54;
        int recordSize = 0x2E0;
        for (int i = 0; i < 0x30; i++) {
            signed char c = v.begin()[base + i * recordSize];
            if (i < 6 && c <= 0)
                group0 = 0;
            if (i < 0x19 && c <= 0)
                group1 = 0;
        }
    }
    if (!group0 && !group1)
        return 6;
    for (int pass = 0; pass < (group1 ? 2 : 1); pass++) {
        char name[0x10];
        for (int k = 0; k < 16; k++) {
            func_0057DA20(name, "%s%04d", pass == 0 ? "l0b" : "l0a", k + 1);
            Slot *slot = func_00430D20(D_00622F4C + 0x13E28, name);
            if (func_00430C50(slot) == 0)
                func_00430A58(slot, 1, 0xC);
        }
    }
    return 0;
}
