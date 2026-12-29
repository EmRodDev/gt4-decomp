/* compiler: ee-gcc2.96-nogcse */
/* NOT MATCHING: 50 of 117 instructions differ. Not part of the build.
 * D382 (ruling): the wait loop is a guarded real do-while, if (flag) { count = 0x78; do { ... }
 * while (flag); }, an accepted natural loop shape (count is set and used only inside the guard).
 * D385 (ruling): Node *self_node = &local is a multi-use pointer to the local node (list insert
 * and removal identity compare); local's fields stay direct. Without it the draft is 52.
 * D554 type audit: the DMA channel table is the shared include/dma_channel.h declaration
 * (volatile GraphicsDmaChannel *D_00629DC8[3], as in the matched func_004A0D00/004A1140/004ABA50). */
#include "spr.h"
typedef unsigned char u8;
#include "dma_channel.h"
struct Node { Node *next; int id; };
struct Chan { char a; u8 flag; char pad[2]; Node *head; int sema; };
struct Sub { char pad[0x1C]; Chan chan[3]; };
struct Spr { char pad[0x50]; Sub sub; };
struct Spr2 { char pad[0x6C]; Chan chan[3]; };
extern "C" int func_005ADB90();
extern "C" int func_005ADBC0();
extern "C" void func_005ADBF0(int);
extern "C" int func_005B72A8();
extern "C" int func_005B72F8();
static inline u8 *flagp(Sub *p, int ch) { return &p->chan[ch].flag; }
extern "C" int func_004A0F68(int ch) {
    Spr *s = (Spr *)spr_base();
    Sub *p = &s->sub;
    Node local;
    int result = 0;
    if (!*flagp(p, ch)) return 0;
    Node *self_node = &local;
    int id = func_005ADB90();
    local.id = id;
    int count;
    Node **head;
    func_005B72A8();
    head = &((Spr2 *)s)->chan[ch].head;
    local.next = *head;
    *head = self_node;
    func_005B72F8();
    if (*flagp(p, ch)) {
        count = 0x78;
        do {
            if (--count < 0) {
                volatile GraphicsDmaChannel *d = D_00629DC8[ch];
                ((Spr2 *)s)->chan[ch].flag = 0;
                ((Spr2 *)s)->chan[ch].head = 0;
                while (d->control & 0x100) d->control &= ~0x100;
                result = -1;
                break;
            }
            func_005ADBC0();
        } while (*flagp(p, ch));
    }
    Node **h2 = &p->chan[ch].head;
    Node *prev = 0;
    func_005B72A8();
    Node *cur = *h2;
    while (cur) {
        if (cur == self_node) {
            if (!prev) *h2 = local.next;
            else prev->next = local.next;
            break;
        }
        prev = cur; cur = prev->next;
    }
    func_005B72F8();
    func_005ADBF0(id);
    return result;
}
