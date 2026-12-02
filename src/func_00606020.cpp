/* compiler: ee-gcc2.96-stl */
/* SGI STL __default_alloc_template<false, 0>::_S_chunk_alloc (include/stl/stl_alloc.h), spelled
   out as a plain function like its sibling _S_refill (func_00605EA8): hands out __nobjs objects
   of __size bytes from the current chunk, refilling the chunk from malloc (then the larger free
   lists, then the OOM allocator).
   The allocator's statics keep their real names (_S_start_free = D_00617A88, _S_end_free =
   D_00617A80, _S_heap_size = D_00617A84, _S_free_list = D_00659E30): gcse hashes a SYMBOL_REF by
   its name, and only the mangled names give the original's register order for the %hi parts. */
typedef unsigned int size_t;

template <bool threads, int inst>
class __default_alloc_template {
public:
    enum { _ALIGN = 8 };
    enum { _MAX_BYTES = 128 };
    union _Obj {
        union _Obj *_M_free_list_link;
        char _M_client_data[1];
    };
    static size_t _S_round_up(size_t __bytes)
    {
        return (((__bytes) + (size_t)_ALIGN - 1) & ~((size_t)_ALIGN - 1));
    }
    static size_t _S_freelist_index(size_t __bytes)
    {
        return (((__bytes) + (size_t)_ALIGN - 1) / (size_t)_ALIGN - 1);
    }
    static _Obj *_S_free_list[];
    static char *_S_start_free;
    static char *_S_end_free;
    static size_t _S_heap_size;
};
typedef __default_alloc_template<false, 0> alloc;
typedef alloc::_Obj _Obj;

extern "C" void *func_00575DC8(size_t __n);   /* malloc */
extern "C" void *func_00605F40(size_t __n);   /* __malloc_alloc_template<0>::_S_oom_malloc */

static inline void *malloc_alloc_allocate(size_t __n)
{
    void *__result = func_00575DC8(__n);
    if (0 == __result) __result = func_00605F40(__n);
    return __result;
}

extern "C" char *func_00606020(size_t __size, int &__nobjs)
{
    char *__result;
    size_t __total_bytes = __size * __nobjs;
    size_t __bytes_left = alloc::_S_end_free - alloc::_S_start_free;

    if (__bytes_left >= __total_bytes) {
        __result = alloc::_S_start_free;
        alloc::_S_start_free += __total_bytes;
        return (__result);
    } else if (__bytes_left >= __size) {
        __nobjs = (int)(__bytes_left / __size);
        __total_bytes = __size * __nobjs;
        __result = alloc::_S_start_free;
        alloc::_S_start_free += __total_bytes;
        return (__result);
    } else {
        size_t __bytes_to_get =
            2 * __total_bytes + alloc::_S_round_up(alloc::_S_heap_size >> 4);
        if (__bytes_left > 0) {
            _Obj **__my_free_list =
                alloc::_S_free_list + alloc::_S_freelist_index(__bytes_left);

            ((_Obj *)alloc::_S_start_free)->_M_free_list_link = *__my_free_list;
            *__my_free_list = (_Obj *)alloc::_S_start_free;
        }
        alloc::_S_start_free = (char *)func_00575DC8(__bytes_to_get);
        if (0 == alloc::_S_start_free) {
            size_t __i;
            _Obj **__my_free_list;
            _Obj *__p;
            for (__i = __size; __i <= alloc::_MAX_BYTES; __i += alloc::_ALIGN) {
                __my_free_list = alloc::_S_free_list + alloc::_S_freelist_index(__i);
                __p = *__my_free_list;
                if (0 != __p) {
                    *__my_free_list = __p->_M_free_list_link;
                    alloc::_S_start_free = (char *)__p;
                    alloc::_S_end_free = alloc::_S_start_free + __i;
                    return (func_00606020(__size, __nobjs));
                }
            }
            alloc::_S_end_free = 0;
            alloc::_S_start_free = (char *)malloc_alloc_allocate(__bytes_to_get);
        }
        alloc::_S_heap_size += __bytes_to_get;
        alloc::_S_end_free = alloc::_S_start_free + __bytes_to_get;
        return (func_00606020(__size, __nobjs));
    }
}
