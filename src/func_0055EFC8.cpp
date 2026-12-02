typedef unsigned char u8;
typedef unsigned short u16;

/* A bit set; a packet's second block (layout as in func_0055FCB0). */
struct BitsetBlock {
    u16 length;
    u16 flags;
    u8 bitCount;
    u8 bits[31];
};

/* Returns 1 when bit i of the set is on, 0 when it is off or out of range. */
extern "C" int func_0055EFC8(const BitsetBlock *b, int i) {
    if (i >= 0 && i < b->bitCount) {
        int mask = 1 << (i & 7);
        if (b->bits[i >> 3] & mask)
            return 1;
    }
    return 0;
}
