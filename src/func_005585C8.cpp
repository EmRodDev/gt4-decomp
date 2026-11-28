/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Self { char pad[0x7A0]; Self(float volume); };
struct Callback { void (*fn)(void); int zero; };

extern "C" {
extern int D_0064D260;
struct Handle { int h; };
extern Handle D_0064D25C;
extern void *D_0064D258;
extern void *D_0064D254;
extern Self *D_00873560;
void *func_005C1498(unsigned int);
void func_00557C70(Self *self, float volume);
Handle func_005782E8(int a0, int a1);
void *func_00578B50(unsigned int mode, int c);
void *func_00578610(void *);
void *func_00575098(void *, void *);
void func_005788B8(void *);
void func_00558960(float value);
void func_00558578(void);
void func_005585A0(void);

void func_005585C8(float volume)
{
    Callback cb;
    if (D_0064D260 == 0) {
        D_00873560 = new Self(volume);
        D_0064D25C = func_005782E8(1, 1);
        cb.fn = func_00558578;
        cb.zero = 0;
        D_0064D254 = func_00575098(&cb, func_00578610(func_00578B50(3, 2)));
        func_005788B8(D_0064D254);
        cb.fn = func_005585A0;
        cb.zero = 0;
        D_0064D258 = func_00575098(&cb, func_00578610(func_00578B50(2, 0)));
        func_005788B8(D_0064D258);
        func_00558960(1.0f);
        D_0064D260 = 1;
    }
}
}
