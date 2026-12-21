/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 41 of 97 instructions differ. Not part of the build.
 * Left: retail reads the both-endian volume size by forming the field address first
 * (addiu v0, s0, 0x50; lwl/lwr) and stores it with an aligned sw (memcpy gives swl/swr, a
 * packed-struct read folds the offset), and the saved registers are numbered differently
 * (retail: size s4, root s5, D_006C83D8 high half s2, 0xFF s6, D_0086CD40 high half fp).
 * The 0xFF (set terminator) case returns without a value as in the original draft; `return 0`
 * there changes the block layout (54). */
/* Scans the ISO 9660 volume descriptors from sector base+16: returns the volume size and the
 * root directory record of the primary descriptor (type 1), 0 on a bad or missing descriptor. */
typedef struct DirRecord { unsigned char b[0x22]; } DirRecord;
typedef struct VolumeDescriptor {
    unsigned char type;
    unsigned char id[5];
    unsigned char pad6[0x50 - 6];
    unsigned char volumeSize[8];
    unsigned char pad58[0x9C - 0x58];
    DirRecord root;
} VolumeDescriptor;
void *memcpy(void *, const void *, unsigned int);
typedef struct { int v __attribute__((packed)); } U32;
extern unsigned char D_006C83D8[];
extern int D_0086CD40;
extern int D_0086CD44;
extern VolumeDescriptor *func_00548A80(int sector, int flags);
extern int func_00594470(const unsigned char *a, const unsigned char *b, int n);
extern int func_00548D20(VolumeDescriptor *desc);
extern void func_005485D8(int a, int b);

int func_00548E20(int *size, DirRecord *root, int base) {
    int sector;
    VolumeDescriptor *p;
    for (sector = base + 16;; sector++) {
        p = func_00548A80(sector, 0);
        if (p == 0)
            return 0;
        if (func_00594470(p->id, D_006C83D8, 5) != 0)
            return 0;
        switch (p->type) {
        case 0:
        case 2:
        case 3:
            continue;
        case 1:
            memcpy(size, p->volumeSize, 4);
            *root = p->root;
            D_0086CD40 = sector;
            D_0086CD44 = func_00548D20(p);
            if (base == 0)
                func_005485D8(D_0086CD40, D_0086CD44);
            return 1;
        case 0xFF:
            return;
        default:
            return 0;
        }
    }
}
