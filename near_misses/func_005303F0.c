/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 20 of 99 instructions differ. Not part of the build.
 * Lever (D54): `buf = D_00868190;` set before the func_00532D98() call: the buffer address then
 * lives in $s2 across the call and the settings block allocates like retail (76/100 -> 20/99,
 * retail's length). Left: retail sets the buffer's %hi after the call (lui $a1 after the pair
 * store, addiu $s2 later) and loads x14 into $v0, x4 straight into $a3, the Api pointer into $a1
 * and x18 into $a2 before the three stores; ours loads x4 into $a1 and copies it to $a3. */
/* Sends a typed data message (type 0x19) to the peer named in the request: validates it, stores
 * the request settings, resolves the peer Id, then builds the packet {len, 0x8001, 8, Pair,
 * [0x8002, len, data]} in the shared send buffer. */
typedef struct Id Id;
struct Id { unsigned int lo, hi; };
typedef struct Pair Pair;
struct Pair { int a, b; };
typedef struct Req Req;
struct Req { int kind; int x4; int x8; int len; void *data; int x14; int x18; };
typedef struct Settings Settings;
struct Settings { int x8; int x4; int x14; int x18; };
typedef struct Api Api;
struct Api {
    char pad[0x44];
    int (*resolve)(Id *out, Api *api, int x18, int x4);
    char pad48[0x70 - 0x48];
    int (*isNull)(Id id);
};
extern Settings D_0064B488;
extern Api *D_0064B4B0;
extern unsigned char D_00868190[];
extern int func_00532D98();
extern int func_00535780(unsigned int r);
extern int func_00538F70(unsigned char *p, unsigned int v);
extern void *func_005A4724(void *dst, const void *src, unsigned int n);
extern int func_00531F40(int c, Id id, unsigned int type, unsigned int sub, int len, void *data);

int func_005303F0(Req *r) {
    Pair pair;
    Id key;
    int e;
    int kind;
    int x4, x18, x14;
    Api *api;
    unsigned char *buf, *p;
    unsigned short total;
    if (r->x14 == 0)
        return 0x17;
    kind = r->kind;
    if (kind != 1)
        return 0x26;
    if (r->len >= 0x12D)
        return 0x17;
    buf = D_00868190;
    e = func_00532D98();
    if (e != 0)
        return e;
    D_0064B488.x8 = r->x8;
    *(long long *)&pair = 0;
    x14 = r->x14;
    x4 = r->x4;
    api = D_0064B4B0;
    x18 = r->x18;
    D_0064B488.x14 = x14;
    D_0064B488.x4 = x4;
    D_0064B488.x18 = x18;
    e = func_00535780(api->resolve(&key, api, x18, x4));
    if (e != 0)
        return e;
    if (D_0064B4B0->isNull(key))
        return 0x23;
    func_00538F70(buf + 2, 0x8001);
    p = buf + 0xE;
    func_00538F70(buf + 4, 8);
    pair.a = r->x4;
    pair.b = kind;
    *(Pair *)(buf + 6) = pair;
    if (r->len > 0) {
        func_00538F70(p, 0x8002);
        func_00538F70(buf + 0x10, (unsigned short)r->len);
        p = buf + 0x12;
        func_005A4724(p, r->data, r->len);
        p += r->len;
    }
    total = p - buf;
    *(unsigned short *)buf = total;
    return func_00531F40(0, key, 0, 0x19, total, buf);
}
