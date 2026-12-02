/* Binds item `index` into the channel named by `addr` (looked up through func_00523D48's slot
 * number), lets func_00528600 accept it, then sends the peer a 4-byte message: command
 * func_00525648(7, 4) plus the channel byte. Packet is the helper of func_005271C0 with the
 * zeroing done by clear() right before the add, as retail stores the zero size/count after the
 * command call. Field names are provisional. */
struct Addr { unsigned char b0, b1, channel, b3; };
struct Item { char pad[0x44]; };
struct Channel { Item **slots; char pad4[0xC]; int refs; char pad14[4]; };
struct Self { char pad0[0x84]; Item *items; Channel *channels; };
struct Message { short command; unsigned char channel; };
struct Entry { void *ptr; int size; };
struct Packet {
    Entry entries[8]; int size, count;
    void clear() { count=0; size=0; }
    void add(void * const p, const int n) {
        entries[count].ptr=p;
        entries[count].size=n;
        size = size+n;
        count = count+1;
    }
};
extern "C" int func_00523D48(Self *self, unsigned short *out);
extern "C" int func_00525648(int, int) throw() __attribute__((const));
extern "C" int func_00527488(Self *, Item *, unsigned short, Packet *) throw();
extern "C" int func_00528600(Self *, Channel *, unsigned short);

extern "C" int func_00526C00(Self *self, unsigned short index, const Addr *addr) {
    Addr a = *addr;
    Message msg;
    Packet packet;
    unsigned short slot;
    func_00523D48(self, &slot);
    if (self->channels != 0) {
        if (self->channels[a.channel].slots[slot] != 0) {
            Channel *ch = &self->channels[a.channel];
            ch->slots[index] = &self->items[index];
            ch->refs++;
            int r = func_00528600(self, ch, slot);
            if (r != 0)
                return r;
            msg.command = func_00525648(7, 4);
            msg.channel = a.channel;
            packet.clear();
            packet.add(&msg, 4);
            r = func_00527488(self, &self->items[index], 0xF000, &packet);
            if (r != 0)
                return r;
        }
    }
    return 0;
}
