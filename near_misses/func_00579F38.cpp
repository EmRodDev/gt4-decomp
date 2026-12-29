/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 50 of 72 instructions differ (the draft is 71 long, one short). Not part of the
 * build. (match.py check prints 49 of 71: it cuts the original to the length of a draft that ends
 * in jr $ra.)
 * D609: src++ right after *dst++ = c, and the divisor d computed before m = D_00655888[c] * state
 * (53 -> 50). These are independent loads after the dst store; retail interleaves them (lbu, lwc1,
 * lbu, mul.s, lbu at 00579FF4-0057A00C), and the dst store still issues first.
 * D75: early return for n == 0 instead of wrapping the body in if (n).
 * D442 ruling: *dst++ = c is stored BEFORE m = D_00655888[c] * state, as in retail (sb at 00579FE0
 * issues before the lbu/lwc1 table loads at 00579FF4-0057A00C). The earlier 47 text computed m
 * first: a float-table load moved ahead of a possibly-aliasing u8 store under no-strict-aliasing,
 * so it was unfaithful and is retracted (same class as the D441 004AB930 retraction).
 * Left: retail allocates dst/src/n to s0/s1/s2, ours n to s0 (global-alloc priority), so every
 * register in the loop and the prologue differs; retail also builds the divisor as
 * ((a | b) | e) | K with the s16 lookup last (ours reassociates) and keeps the bne delay slot
 * empty (src++ mid-body). Loaded-value locals / |= chain 55-56. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

static inline u32 bits(f32 f) { union { f32 f; u32 u; } b; b.f = f; return b.u; }
static inline f32 real(u32 u) { union { u32 u; f32 f; } b; b.u = u; return b.f; }

extern "C" s32 func_00572C90(u8 *data, s32 len);
extern f32 D_00655888[256];
extern u8 D_00655C90[256];

/* Stream cipher over a float-valued state: each output byte mixes the input with the state's
   low bytes; the state is then multiplied by a per-byte factor and divided by a value built
   from three substituted state bytes. Returns the input checksum with the first byte on top. */
extern "C" s32 func_00579F38(u8 *dst, u8 *src, s32 n) {
    u32 sum = func_00572C90(src, n);
    if (n == 0)
        return sum;
    u32 low = sum & 0xFFFFFF;
    sum = low | (src[0] << 24);
    f32 state = real(low | 0x3F000000);
    u8 *end = dst + n;
    while (dst != end) {
        u32 s = bits(state);
        u32 s8 = s >> 8;
        u32 s16 = s >> 16;
        u8 c = src[0] ^ s8 ^ (s ^ s16);
        *dst++ = c;
        src++;
        u32 d = (D_00655C90[s & 0xFF] << 16) | (D_00655C90[s8 & 0xFF] << 8) | D_00655C90[s16 & 0xFF] | 0x3F000000;
        f32 m = D_00655888[c] * state;
        state = m / real(d);
    }
    return sum;
}
