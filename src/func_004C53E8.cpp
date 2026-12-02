typedef unsigned short u16;
typedef unsigned char u8;
extern "C" u16 D_006B9980[];
extern "C" u16 D_006B9998[];
extern "C" u16 D_006B99B0[];
extern "C" int func_004C8ED0(u16 *s);
extern "C" void func_004C8F08(u16 *d, u16 *s);
extern "C" int func_004C9330(u8 *s);

extern "C" void func_004C53E8(u16 *out, u8 *num, int kind, unsigned int size)
{
    u16 buf[0x28];
    u16 *p = buf;
    u16 *tab;
    if (kind == 13)
        tab = D_006B9980;
    else
        tab = D_006B9998;
    int len = func_004C9330(num);
    u8 *q = num + len - 1;
    if (*q != '0')
        *p++ = tab[*q - '0'];
    q = num + len - 2;
    for (int i = 1; i < len; i++, q--) {
        u16 d = 0;
        if (*q != '0')
            d = tab[*q - '0'];
        int r = i % 4;
        if (r == 0) {
            int z;
            u8 *s;
            s = q;
            z = 0;
            if (q != num && *q == '0') {
                do {
                    do { z++; } while (0);
                } while (z < 4 && --s != num && *s == '0');
            }
            if (z != 4) {
                *p++ = D_006B99B0[i / 4 + 1];
                if (d)
                    *p++ = d;
            }
        } else if (*q != '0') {
            u16 u;
            if (r == 1)
                u = tab[10];
            else
                u = D_006B99B0[r - 2];
            *p++ = u;
            if (*q != '1')
                *p++ = d;
        }
    }
    *p = 0;
    if (size < (unsigned)(func_004C8ED0(buf) * 2 + 2))
        *out = 0;
    else
        func_004C8F08(out, buf);
}
