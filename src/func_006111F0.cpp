/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Ring buffer append (RingBuffer<char>): copies up to the free space, advances the write
   position with wrap-around and updates the counters. Field names are provisional. */
struct Ring {
    unsigned size;
    char *base;
    int written;
    int space;
    int lowWater;
    int budget;
    int reserve;
    char pad1C[4];
    char *pos;
    /* free space, clamped at zero */
    int avail() const { return space < 0 ? 0 : space; }
};
extern "C" void func_006112C0(Ring *ring, char *pos, char *src, int count);

extern "C" int func_006111F0(Ring *r, char *src, int n) {
    if (r->avail() < n) n = r->avail();
    func_006112C0(r, r->pos, src, n);
    char *pos = r->pos + n;
    char *wrapped = pos - (int)r->base;
    r->pos = pos;
    if ((unsigned)wrapped >= r->size) r->pos = wrapped;
    int left = r->space - n;
    int low = (left < 0 ? 0 : left) + r->reserve;
    r->written += n;
    r->space = left;
    if (low < r->lowWater) r->lowWater = low;
    r->budget -= n;
    return n;
}
