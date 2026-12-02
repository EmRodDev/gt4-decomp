/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Out {
    const unsigned char *data;
    unsigned int size;
    unsigned short f8;
    unsigned short fA;
    unsigned short fC;
    unsigned char fE;
};
extern "C" int func_004C92D8(const unsigned char *a, const unsigned char *b, unsigned int n);
extern const unsigned char D_006BA2C0[];

#define GET32(p) ((((p)[0] << 24) & 0xff000000) | (((p)[1] << 16) & 0xff0000) | (((p)[2] << 8) & 0xff00) | ((p)[3] & 0xff))
#define GET16(p) ((((p)[0] << 8) & 0xff00) | ((p)[1] & 0xff))

extern "C" int func_004C9BD0(Out *out, const unsigned char *p, int off)
{
    out->size = GET32(p + 0xC);
    if (out->size < 9)
        return 0x80004475;
    out->data = p + off + 0xC;
    if (func_004C92D8(out->data, D_006BA2C0, 4) != 0)
        return 0x80004475;
    if (func_004C92D8(out->data + out->size - 4, D_006BA2C0, 4) != 0)
        return 0x80004475;
    out->data += 4;
    out->size -= 8;
    out->f8 = GET16(p + 0x12);
    if (out->f8 > 0x800)
        return 0x80004475;
    unsigned int v = GET32(p + 0x14);
    out->fA = v >> 16;
    out->fC = v;
    if (out->fA > 0x400)
        return 0x80004475;
    if (out->fC > 0x400)
        return 0x80004475;
    out->fE = p[0x1B];
    return 0;
}
