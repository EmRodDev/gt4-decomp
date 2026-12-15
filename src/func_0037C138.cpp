/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"
#include "m2c_macros.h"

static inline float sqrt_(float x) { float r; __asm__ volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

extern "C" f32 func_0036EA50(void *) throw();
extern "C" f32 func_0036EA98(void *) throw();
extern "C" f32 func_0036EBE8(f32, f32, f32);
extern "C" f32 func_0036EDB0(f32);
extern "C" void func_00384E58(char *, s32, f32, f32, f32);
extern "C" void func_00384EE8(char *, s32, s32, f32, f32);
extern "C" void func_00385058(char *, f32, f32, f32, f32, f32, f32, f32);
extern "C" void func_00385098(char *, f32);
extern "C" f32 RaceCourse__getCourseLength(void *);
extern "C" f32 func_003DDBC8(s32, f32);
extern "C" void func_003FC618(char *, f32 *);
extern "C" void func_003FC7B0(f32 *, char *, f32);
extern "C" void func_003FC860(f32 *, char *, f32);
extern "C" f32 func_003FC8E8(char *, s32 *, f32);
extern "C" f32 func_003FC9A0(char *, s32, s32 *);
extern "C" f32 func_003FD260(s32, char *);
extern "C" f32 func_003FD7E0(f32, f32, f32, f32);
extern "C" void func_004A0690();
extern "C" void func_004A06F0();
extern "C" void func_004A53F8();
extern "C" void func_004A5400();
extern "C" void func_004A7454();
extern "C" void func_004A7550(char *);
extern "C" void func_004A7844(f32, f32, f32);
extern "C" void func_004A7988(f32);
extern "C" void func_004A79B0(f32);
extern "C" void func_004A79D8(f32);
extern "C" f32 func_00578598(s32);
extern "C" f32 func_0057D008(f32);
extern "C" f32 func_005F5010(f32 *);
extern "C" void func_005F5040(f32 *, f32 *);
extern "C" void func_005F5230(f32 *, char *);
extern "C" void func_005F5268(f32 *, f32 *);

extern "C" s32 func_0037C138(char *self, char *owner, s32 unused, char *car) {
    f32 pos[3];
    f32 src[3];
    f32 dir[3];
    f32 ang[3];
    f32 c1[3];
    f32 c2[2];
    s32 done;
    s32 flags;
    f32 roll = 0.0f;
    char *p = M2C_FIELD(self, char **, 0x198);
    flags = 0;
    s32 mode = M2C_FIELD(p, s32 *, 0) & 0x30;
    f32 zoomDiv = M2C_FIELD(self, f32 *, 0x14C);
    f32 t;
    switch (mode) {
    case 0x10:
        t = func_003FC9A0(p, M2C_FIELD(self, s32 *, 0x140), &done);
        break;
    case 0:
    default:
        t = func_003FC8E8(p, &done, func_003FD7E0(M2C_FIELD(p, f32 *, 4), M2C_FIELD(p, f32 *, 8),
            RaceCourse__getCourseLength(M2C_FIELD(self, void **, 0x190)), M2C_FIELD(car, f32 *, 0x34)));
        break;
    }
    if (M2C_FIELD(self, s32 *, 0x184) && t > 0.5f)
        M2C_FIELD(self, s32 *, 0x180) = 1;
    f32 *c1x = c1;
    f32 *c1y = &c1[1];
    f32 *c1z = &c1[2];
    func_003FC860(c1x, p + 0x64, t);
    if (M2C_FIELD(self, s32 *, 0x180)) {
        *c1x = 1.0f;
        *c1y = 1.0f;
        *c1z = 1.0f;
    }
    f32 *c2p = c2;
    f32 *c2y = &c2[1];
    func_003FC860(c2p, p + 0x50, t);
    char *fa;
    char *fb;
    char *fc;
    char *fd;
    if (M2C_FIELD(self, s32 *, 0x184)) {
        fa = self + 0x450;
        func_00385058(fa, *c1x, 50.0f, -20.0f, 1.0f, 1.5f, 100.0f, 100.0f);
        fb = self + 0x474;
        func_00385058(fb, *c1y, 50.0f, -20.0f, 1.0f, 1.5f, 100.0f, 100.0f);
        fc = self + 0x498;
        func_00385058(fc, *c2p, 70.0f, -20.0f, 1.0f, 2.0f, 150.0f, 150.0f);
        fd = self + 0x4BC;
        func_00385058(fd, *c2y, 70.0f, -20.0f, 1.0f, 2.0f, 150.0f, 150.0f);
    } else {
        fa = self + 0x450;
        func_00385098(fa, *c1x);
        fb = self + 0x474;
        func_00385098(fb, *c1y);
        fc = self + 0x498;
        fd = self + 0x4BC;
        func_00385098(fc, *c2p);
        func_00385098(fd, *c2y);
    }
    *c1x = *(f32 *)fa;
    *c1y = *(f32 *)fb;
    *c2p = *(f32 *)fc;
    do { *c2y = *(f32 *)fd; } while (0);
    s32 use = M2C_FIELD(self, s32 *, 0x1A0);
    if (M2C_FIELD(self, s32 *, 0x188) && (M2C_FIELD(p, s32 *, 0) & 0x200)) {
        if (!M2C_FIELD(self, s32 *, 0x180))
            use = 0;
    }
    f32 *sp;
    if (!use) {
        sp = src;
        func_003FC7B0(sp, p + 0x40, t);
        do { zoomDiv = 1.0f; } while (0);
    } else {
        sp = src;
        roll = 0x1.333332p-2f;
        func_003FC618(car, sp);
        func_005F5230(sp, self + 0xDC);
    }
    s32 had = M2C_FIELD(self, s32 *, 0x1A0) != 0;
    func_003FC7B0(pos, p + 0x34, t);
    f32 *d = dir;
    func_005F5040(sp, d);
    func_005F5268(d, pos);
    f32 dist = sqrt_(func_005F5010(d));
    ang[0] = func_0036EA50(d);
    f32 yv = func_0036EA98(d);
    f32 *ay = &ang[1];
    f32 *az = &ang[2];
    *ay = yv;
    *az = 0.0f;
    if (M2C_FIELD(p, s32 *, 0x6C))
        *az = func_003DDBC8(M2C_FIELD(p, s32 *, 0x6C), t);
    f32 lo = M2C_FIELD(p, f32 *, 0x5C);
    f32 hi = M2C_FIELD(p, f32 *, 0x60);
    f32 raw = func_003DDBC8(M2C_FIELD(p, s32 *, 0x4C), t);
    f32 fov;
    if (M2C_FIELD(p, s32 *, 0) & 0x100)
        fov = 2.0f * func_0057D008(1.0f / ((dist + dist) / raw)) / 0.017453292f;
    else
        fov = raw;
    if (fov <= lo)
        fov = lo;
    if (hi <= fov)
        fov = hi;
    f32 zoom = fov / zoomDiv;
    if (zoom < 1.0f)
        zoom = 1.0f;
    *ay = *ay - *c2p * zoom * 0.5f;
    ang[0] = func_0036EBE8(ang[0], zoom, roll);
    ang[0] += *c2y * zoom * 0.5f;
    char *ga, *gb, *gc, *gd, *ge;
    if (M2C_FIELD(self, s32 *, 0x184)) {
        ga = self + 0x1B0;
        gb = self + 0x2DC;
        func_00384E58(ga, M2C_FIELD(self, s32 *, 0x1AC), ang[0], ang[0], *c1x);
        func_00384E58(gb, M2C_FIELD(self, s32 *, 0x1AC), *ay, *ay, *c1y);
        gc = self + 0x408;
        func_00385058(gc, *az, 300.0f, -40.0f, 1.0f, 0.0f, 150.0f, 150.0f);
        gd = self + 0x42C;
        func_00385058(gd, fov, 100.0f, -20.0f, 1.0f, 0.0f, 150.0f, 100.0f);
        f32 r = 1.0f;
        if (func_00578598(M2C_FIELD(self, s32 *, 0x1AC)) < 0.16f)
            r = func_00578598(M2C_FIELD(self, s32 *, 0x1AC)) - 0.5f;
        ge = self + 0x4E0;
        func_00385058(ge, r, 50.0f, -20.0f, 1.0f, 2.0f, 25.0f, 25.0f);
    } else {
        ga = self + 0x1B0;
        gb = self + 0x2DC;
        gc = self + 0x408;
        gd = self + 0x42C;
        ge = self + 0x4E0;
    }
    s32 flag = *c1x <= 1.0f;
    func_00384EE8(ga, M2C_FIELD(self, s32 *, 0x1AC), flag, ang[0], *c1x);
    flag = *c1y <= 1.0f;
    func_00384EE8(gb, M2C_FIELD(self, s32 *, 0x1AC), flag, *ay, *c1y);
    func_00385098(gc, *az);
    func_00385098(gd, fov);
    func_00385098(ge, 2.0f);
    if (had) {
        ang[0] = *(f32 *)ga;
        *ay = *(f32 *)gb;
        *az = *(f32 *)gc;
    }
    fov = *(f32 *)gd;
    *az = *az * M2C_FIELD(self, f32 *, 0x1A4);
    func_004A0690();
    func_004A53F8();
    func_004A7454();
    func_004A79D8(*az);
    func_004A7988(ang[0]);
    func_004A79B0(*ay);
    f32 *ax = ang;
    f32 *py = &pos[1];
    f32 *pz = &pos[2];
    func_004A7844(-pos[0], -*py, -*pz);
    func_004A7550(self + 0x100);
    func_004A5400();
    func_004A06F0();
    if (M2C_FIELD(car, s32 *, 0x10))
        dist = func_003FD260(M2C_FIELD(car, s32 *, 0x10), self + 0x100) + 0.7f;
    f32 k = *(f32 *)ge;
    if (k <= 0.0f)
        k = 0.0f;
    if (1.0f <= k)
        k = 1.0f;
    dist *= k;
    if (dist <= 0.001f)
        dist = 0.001f;
    if (100000.0f <= dist)
        dist = 100000.0f;
    f32 m = func_0036EDB0(fov);
    if (dist < m)
        dist = m;
    fov = fov / zoomDiv;
    M2C_FIELD(self, f32 *, 8) = dist;
    M2C_FIELD(self, f32 *, 0x34) = *ax;
    M2C_FIELD(self, f32 *, 0xC) = fov;
    M2C_FIELD(self, f32 *, 0x38) = *ay;
    M2C_FIELD(self, f32 *, 0x3C) = *az;
    M2C_FIELD(self, f32 *, 0x28) = -pos[0];
    M2C_FIELD(self, f32 *, 0x2C) = -*py;
    M2C_FIELD(self, f32 *, 0x30) = -*pz;
    if (0.0f < M2C_FIELD(p, f32 *, 0xC))
        flags = 0x2000;
    if (0.0f < M2C_FIELD(p, f32 *, 0x10))
        flags |= 0x4000;
    if (0.0f < M2C_FIELD(p, f32 *, 0x14))
        flags |= 0x8000;
    M2C_FIELD(self, s32 *, 0x184) = 0;
    M2C_FIELD(self, s32 *, 0xEC) = flags;
    M2C_FIELD(self, s32 *, 0x188) = 0;
    if (done)
        M2C_FIELD(self, s32 *, 0xE8) = 3;
    return 1;
}
