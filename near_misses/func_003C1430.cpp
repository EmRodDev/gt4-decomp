/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 36 of 189 instructions differ. Not part of the build.
 * D522 (fresh rewrite review, work/r617/scratch-rewrites.tsv): the friction product is written
 * t->friction * (e + e) * vn (the same value; it was (e + e) * t->friction * vn): 38 -> 36, memory ops 55/55,
 * memory-order blocks 4 -> 2. The rest of the text is unchanged.
 * D508 (fork review): adopted as the fork clean text (was 132, D420 r515). It is natural and faithful:
 * no do-while/volatile/alias/constant temp, with memory ops 55/55. Its 4 differing blocks are scheduler choices: the
 * life store ahead of the px store, as the source has it, and friction loaded before bounce.
 * Five consistent placements of the ax/ay/az triple stay at 38. The climb's 25 and 27 need asymmetric forms
 * (ay alone moved, az alone inlined; a one-off nz * pz and a single-use r2), which are rejected.
 * SparkParticle::Update: ages the particle, applies drag, gravity and random wind to its velocity, moves it,
 * and bounces it off its plane with friction. Returns 0 once its life runs out, otherwise 1. */
struct ParticleParam {
    float drag;      /* 0x00 */
    float gravity;   /* 0x04 */
    float bounce;    /* 0x08 */
    float friction;  /* 0x0C */
    char pad10[0x34 - 0x10];
    float lifeScale; /* 0x34 */
    char pad38[0x88 - 0x38];
    float windStart; /* 0x88 */
    float windEnd;   /* 0x8C */
    float windRate;  /* 0x90 */
    float wind;      /* 0x94 */
};
extern ParticleParam particle_param_;
extern "C" float pglmRandom(void);

struct ParticleBase {
    int m0;
};
struct Particle : ParticleBase {
    virtual int getClassID();
    virtual int Update(float dt, bool init);
    virtual void Render();
    virtual void Init();
};
struct SparkParticle : Particle {
    unsigned short flags;
    short heat;
    float px, py, pz;
    float m18;
    float vx, vy, vz;
    float mass;
    float size;
    float nx, ny, nz, nd;
    float life;
    float lifeMax;
    int Update(float dt, bool init);
};

static inline float rsqrt_s(float a, float b)
{
    float r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

int SparkParticle::Update(float dt, bool init)
{
    if (init)
        Init();
    float l = life - dt;
    life = l;
    if (l < 0.0f)
        return 0;
    ParticleParam *t = &particle_param_;
    float age = lifeMax - l;
    float m = mass * dt;
    float k = -size * size * t->drag * m;
    px += vx * dt;
    py += vy * dt;
    pz += vz * dt;
    float rx = k * vx * vx;
    float dx = vx < 0.0f ? -rx : rx;
    float g = t->gravity * dt;
    float ry = k * vy * vy;
    float dy = (vy < 0.0f ? -ry : ry) - g;
    float rz = k * vz * vz;
    float dz = vz < 0.0f ? -rz : rz;
    if (t->windStart < age && age < t->windEnd) {
        if (pglmRandom() < t->windRate)
            dy += t->wind * (float)heat * (1.0f / 1024.0f) * m;
    }
    float nvx = vx + dx;
    float nvy = vy + dy;
    float nvz = vz + dz;
    vx = nvx;
    vy = nvy;
    vz = nvz;
    float dist = px * nx + py * ny + pz * nz + nd;
    if (dist < 0.0f) {
        float vn = nvx * nx + nvy * ny + nvz * nz;
        life *= t->lifeScale;
        px -= dist * nx;
        py -= dist * ny;
        pz -= dist * nz;
        float ax = vn * nx;
        float ay = vn * ny;
        float az = vn * nz;
        float tx = nvx - ax;
        float ty = nvy - ay;
        float tz = nvz - az;
        float e = t->bounce;
        float s = 1.0f - rsqrt_s(t->friction * (e + e) * vn, tx * tx + ty * ty + tz * tz);
        float rx = -e * nvx;
        float ry = -e * nvy;
        float rz = -e * nvz;
        if (s < 0.0f) {
            vx = rx;
            vy = ry;
            vz = rz;
        } else {
            vx = rx + s * tx;
            vy = ry + s * ty;
            vz = rz + s * tz;
        }
    }
    return 1;
}
