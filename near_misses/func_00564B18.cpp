/* NOT MATCHING: 14 of 35 instructions differ. Not part of the build. */
/* D99: real C++ constructor (Base with a virtual destructor, a/b/mC/m10 in the init list) under the
 * default profile; it replaces the C draft that was 6 of 35 only under the excluded nosched1 profile
 * (15 under the allowed ones). Left: retail stores a, b, m10, then the vptr (lui late), then mC; this
 * compile takes the vtable lui right after the multiplies (oracle: 8 ready-list ties in the ctor). */
struct A { char x[168]; };
struct B { char x[108]; };
extern A D_0064C728[];
extern B D_006551B8[];
struct Base { virtual ~Base(); Base(); };
struct Obj : Base {
    A *a; B *b; int mC; int m10;
    Obj(int idx);
    virtual ~Obj();
};
Obj::Obj(int idx) : a(&D_0064C728[idx]), b(&D_006551B8[idx]), mC(0), m10(0) {
}
