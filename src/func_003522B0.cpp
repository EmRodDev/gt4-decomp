struct Obj {
    float f0;
    char pad4[0x1C];
    float f20;
    float pad24;
    float f28;
    float f2C;
    char pad30[0x1C];
    float f4C;
};
extern "C" float func_0057D1F0(float x);
extern "C" float func_0057D2B8(float x);

extern "C" float func_003522B0(Obj *o)
{
    float zero = 0.0f;
    if (o->f4C == zero)
        return zero;
    float a = o->f20;
    float d = o->f28 - a;
    if (a < -0x1.638e36p+0f || a > 0x1.638e36p+0f)
        return zero;
    if (d < -0x1.1c71c6p-1f || d > 0x1.1c71c6p-1f)
        return zero;
    float t = o->f0;
    float c = func_0057D1F0(t) * o->f2C;
    float u = c + func_0057D2B8(t) * o->f28;
    if (u > 0x1.1c71c6p+0f)
        return zero;
    if (u < -0x1.1c71c6p+0f)
        return zero;
    a *= 0x1.218778p+0f;
    return func_0057D2B8(u * 0x1.69e956p+1f) * func_0057D1F0(a) * o->f4C;
}
