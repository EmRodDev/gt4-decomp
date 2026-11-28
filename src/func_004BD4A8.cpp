/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Finds a free 20-byte slot in a track's slot area (after its six-byte index records) and a
 * position between two existing keys where a record of `size` bytes fits (func_004BD038), then
 * registers the new key (func_004BC978 / func_004BC758) and returns the slot and its handle in
 * *out. mode 1 searches from slot 1 up to the row's count; modes 2-3 search the extra slots after
 * them. Returns 0, the callee's negative error, 0x80003A6C (no room) or 0x80001E6C. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct Rec { u16 h0, h2; u8 bytes[6]; u16 hA, hC; u8 len1, len2; u32 tail; u16 h14; u16 pad16; u8 *p18, *p1c; };
struct Ent { u8 *p; u32 size; u16 flag, a, b; char padE[2]; };
struct TblA { char pad0[0x40]; Ent e[16]; };
struct TblB { char pad0[0x50]; Ent e[16]; };
struct Obj { char pad[0x24]; char *tbl; };
struct Rec6 { u8 b[6]; };

extern "C" int func_004BD038(Obj *obj, u16 id, int key, int next, u32 size) throw();
extern "C" int func_004BC978(char *tbl, int id, Rec *rec, int check) throw();
extern "C" u16 func_004BC758(char *tbl, int id, Rec *rec) throw();

/* Big-endian 16-bit key of a six-byte index record. */
static inline int get16(const u8 *p) { return (p[0] << 8) | p[1]; }

extern "C" int func_004BD4A8(Obj *self, u16 id, int size, Rec *out, int mode)
{
    Rec r;
    char *tbl = self->tbl;
    int start = 0, end = 0;
    int n = 0;
    int off;
    int i, j;
    u8 *p;
    u16 key, next;
    int ret;

    switch (mode) {
    case 1:
        start = 1;
        end = ((TblB *)tbl)->e[id & 0xFF].a;
        if ((id & 0xFF00) == 0x200) n = ((TblA *)tbl)->e[id & 0xFF].flag;
        else n = ((TblB *)tbl)->e[id & 0xFF].flag;
        break;
    case 2:
    case 3: {
        start = ((TblB *)tbl)->e[id & 0xFF].a + 1;
        end = ((TblB *)tbl)->e[id & 0xFF].a + ((TblB *)tbl)->e[id & 0xFF].b;
        if ((id & 0xFF00) == 0x200) n = ((TblA *)tbl)->e[id & 0xFF].flag;
        else n = ((TblB *)tbl)->e[id & 0xFF].flag;
        break;
    }
    }

    /* first free 20-byte slot in [start, end]; the slots follow the six-byte index records */
    off = start * 20;
    if ((id & 0xFF00) == 0x200)
        p = (u8 *)&((Rec6 *)(((TblA *)tbl)->e[id & 0xFF].p + off))[((TblA *)tbl)->e[id & 0xFF].a] + 6;
    else
        p = (u8 *)&((Rec6 *)(((TblB *)tbl)->e[id & 0xFF].p + off))[((TblB *)tbl)->e[id & 0xFF].a + ((TblB *)tbl)->e[id & 0xFF].b] + 6;
    for (i = start; i <= end; i++) {
        if ((p[0] | p[1]) == 0) break;
        p += 20;
    }
    if (i > end) return 0x80003A6C;

    /* find two neighbouring keys (key, next) between which `size` bytes fit; key 0 = before
       the first record, next 0 = after the last one */
    p = ((id & 0xFF00) == 0x200 ? ((TblA *)tbl)->e[id & 0xFF].p : ((TblB *)tbl)->e[id & 0xFF].p) + 8;
    key = 0;
    if (n < 2) {
        ret = func_004BD038(self, id, 0, 0, size);
        if (ret < 0) return ret;
        if (ret == 0) return 0x80003A6C;
    } else {
        for (j = 0; j < n; j++) {
            if (j == 0) {
                key = 0;
                next = get16(p);
            } else {
                next = 0;
                key = get16(p);
                p += 6;
                if (j != n - 1) next = get16(p);
            }
            ret = func_004BD038(self, id, key, next, size);
            if (ret > 0) break;
            if (ret < 0) return ret;
        }
        if (j >= n) return 0x80003A6C;
    }
    r.h0 = key;
    if (func_004BC978(tbl, id, &r, 0) < 0) return 0x80001E6C;
    out->h0 = i;
    out->h14 = func_004BC758(tbl, id, &r);
    return 0;
}
