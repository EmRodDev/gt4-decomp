/* compiler: ee-gcc2.9-991111 */
/* sceSifInitRpc-style RPC layer start-up (Sony SDK code built with ee-gcc 2.9): once only, with
   interrupts off around the flag; starts the SIF command layer, fills the RPC data block (packet,
   receive-data and client tables through their uncached addresses, 32 entries each), registers
   the four RPC command handlers (end, bind, call, rdata), and unless the IOP side already reports
   RPC ready, sends the init command from the packet table and waits for the reply before marking
   it ready. */
typedef unsigned int u32;
struct RpcData {
    int pid;
    void *pkt_table;
    int pkt_table_len;
    int unused1;
    int unused2;
    void *rdata_table;
    int rdata_table_len;
    void *client_table;
    int client_table_len;
    int rdata_table_idx;
};
extern int D_006582B4;
extern struct RpcData D_00888240;
extern unsigned int D_00886A40[], D_00887240[], D_00887A40[];
extern void func_005B1328(void *, void *), func_005B1700(void *, void *), func_005B1920(void *, void *), func_005B1438(void *, void *);
extern int func_005B72A8(void);
extern int func_005B72F8(void);
extern void func_005B08C8(void);
extern void func_005B0BB0(unsigned int, void (*)(void *, void *), void *);
extern int func_005AE0B0(unsigned int);
extern int func_005AE0A0(unsigned int, int);
extern unsigned int func_005B0DB0(unsigned int, void *, int, void *, void *, int);
extern int func_005B0880(int);

void func_005B1028(void)
{
    unsigned int *cmdp;

    func_005B72A8();
    if (D_006582B4) {
        func_005B72F8();
        return;
    }
    D_006582B4 = 1;
    func_005B72F8();
    func_005B08C8();
    func_005B72A8();
    D_00888240.pkt_table_len = 32;
    D_00888240.pkt_table = (void *)((u32)D_00886A40 | 0x20000000);
    D_00888240.unused1 = 0;
    D_00888240.rdata_table = (void *)((u32)D_00887240 | 0x20000000);
    D_00888240.unused2 = 0;
    D_00888240.rdata_table_len = 32;
    D_00888240.client_table = (void *)((u32)D_00887A40 | 0x20000000);
    D_00888240.rdata_table_idx = 0;
    D_00888240.client_table_len = 32;
    D_00888240.pid = 1;
    func_005B0BB0(0x80000008, func_005B1328, &D_00888240);
    func_005B0BB0(0x80000009, func_005B1700, &D_00888240);
    func_005B0BB0(0x8000000A, func_005B1920, &D_00888240);
    func_005B0BB0(0x8000000C, func_005B1438, &D_00888240);
    func_005B72F8();
    if (func_005AE0B0(0x80000002))
        return;
    cmdp = &D_00886A40[16];
    cmdp[3] = 1;
    func_005B0DB0(0x80000002, cmdp, 16, 0, 0, 0);
    while (!func_005B0880(0))
        ;
    func_005AE0A0(0x80000002, 1);
}
