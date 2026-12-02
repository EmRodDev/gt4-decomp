/* compiler: ee-gcc2.96-as2004 */
typedef unsigned int u32;
typedef struct U64 { u32 lo, hi; } U64;

/* Opaque handles owned by the network API (pointer-typed: the retail schedule
   shows these loads do not alias the u32 receive counter). */
typedef void *Handle;

struct Obj { Handle handle; char pad4[0x48]; Handle port; };
struct Api { char pad0[0x34]; int (*recv)(Handle, U64 *from, int *len, Handle, int maxlen, u32 *count); };
extern struct Api *D_0064B4B0;
void func_0052B6A0(struct Obj *, U64, int, u32);

/* Drain pending datagrams: keep receiving until the API reports nothing left,
   handing every multi-byte packet to func_0052B6A0. */
int func_0052B610(struct Obj *obj) {
    U64 addr;
    int len;
    /* initialised at declaration as in retail (two zero stores): the counter's address is
       handed to the API before its first assignment in the loop */
    u32 count = 0;
    do {
        count = 0;
        if (D_0064B4B0->recv(obj->handle, &addr, &len, obj->port, 0x5AA, &count) == 0) {
            if (count == 0)
                break;
            if (count >= 2)
                func_0052B6A0(obj, addr, len, count);
        }
    } while (count != 0);
    return 0;
}
