/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING under the project rules: the exact bytes come only from the steering form below
 * (single-use pointer stores through the setf() inline helper, which pins the &from.x/&from.y/&from.z
 * pointer homes). Not part of the build. Removed from src/ on the owner's ruling of 2026-12-20.
 * Natural form (direct member stores, helper removed): 98 of 194 instructions differ. */
/* Initialises a randomised camera/emitter state: two points placed at a
 * random radius (1..7) and angle around the origin with a random height
 * (3..7), two random jitter vectors, a scale (clamped to 1 when tiny), a
 * random roll and field of view, and the packed state flags. */
struct Vec3 { float x, y, z; };
struct Struct_00384908 { float v[4]; };

struct Self {
    char pad0[0xC];
    float fov;
    char pad10[0xE8 - 0x10];
    int active;
    int counter;
    char padF0[0x148 - 0xF0];
    int mode;
    char pad14C[0x180 - 0x14C];
    void *rng;
    int target;
    Struct_00384908 fadeA;
    Struct_00384908 fadeB;
    char pad1A8[0x2D4 - 0x1A8];
    float roll;
    Vec3 from;
    Vec3 to;
    Vec3 jitterA;
    Vec3 jitterB;
    float scale;
    int timer;
    /* Packed state word: low 32 bits, two 8-bit fields at bits 32 and 40
     * the second set to 1, maintained with explicit masks. */
    union {
        unsigned long long bits;
        struct { unsigned int low, high; } half;
    } state;
};

extern "C" void func_00378CB8(Self *self);
extern "C" void func_00384908(Struct_00384908 *arg0, float fparg0);
extern "C" float func_00578598(void *rng);
extern "C" float func_0057D1F0(float a);
extern "C" float func_0057D2B8(float a);

static inline void setf(float *p, float v) { *p = v; }

static inline void placeOnCircle(void *rng, float *x, float *y, float *z)
{
    float radius = func_00578598(rng) * 6.0f + 1.0f;
    float angle = func_00578598(rng) * 6.2831853f;
    setf(x, radius * func_0057D1F0(angle));
    setf(z, radius * func_0057D2B8(angle));
    setf(y, func_00578598(rng) * 4.0f + 3.0f);
}

extern "C" void func_003834A0(Self *self, int target, float scale)
{
    void *rng = self->rng;

    func_00378CB8(self);
    self->mode = 14;
    self->target = target;
    func_00384908(&self->fadeA, 1.0f);
    func_00384908(&self->fadeB, 1.0f);

    placeOnCircle(rng, &self->from.x, &self->from.y, &self->from.z);
    placeOnCircle(rng, &self->to.x, &self->to.y, &self->to.z);

    if (scale < 0.01f)
        scale = 1.0f;
    self->scale = scale;

    setf(&self->jitterA.x, func_00578598(rng) * 1.5f - 0.75f);
    setf(&self->jitterA.y, func_00578598(rng) * 0.6f + 0.4f);
    setf(&self->jitterA.z, func_00578598(rng) * 3.0f - 1.5f);
    setf(&self->jitterB.x, func_00578598(rng) * 1.5f - 0.75f);
    setf(&self->jitterB.y, func_00578598(rng) * 0.6f + 0.4f);
    setf(&self->jitterB.z, func_00578598(rng) * 3.0f - 1.5f);
    self->roll = func_00578598(rng) * 40.0f - 20.0f;

    float fov = func_00578598(rng) * 30.0f;
    self->state.half.low = 0;
    self->state.bits &= ~(0xFFULL << 32);
    self->state.bits &= ~(0xFFULL << 40);
    self->state.bits |= 1ULL << 40;
    self->counter = 0;
    self->active = 1;
    self->timer = 0;
    self->fov = fov + 40.0f;
}
