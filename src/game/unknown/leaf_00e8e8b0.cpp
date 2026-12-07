/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_object016be130.h"

/* derived name: three floats of the swing's parameters */
struct SwingVector00e8e8b0 { /* derived name */
    float x;
    float y;
    float z;
};

/* The emitter's swing parameters: the class, its size (0x88) and its fields
 * are the executable's type registration (type 0x5a8d740, FUN_00cbf840 at
 * 0xcc3585); each pair the fields `<name>0` and `<name>1` */
class EmitterSwing : public Object016b9108
{
  public:
    SwingVector00e8e8b0 amplitude[2];      /* +0x24: amplitude0, amplitude1 */
    SwingVector00e8e8b0 amplitudeRange[2]; /* +0x3c: amplitudeRange0, amplitudeRange1 */
    SwingVector00e8e8b0 cycle[2];          /* +0x54: cycle0, cycle1 */
    SwingVector00e8e8b0 cycleRange[2];     /* +0x6c: cycleRange0, cycleRange1 */
};

static_assert(__builtin_offsetof(EmitterSwing, amplitude) == 0x24, "EmitterSwing::amplitude");
static_assert(sizeof(EmitterSwing) == 0x88, "EmitterSwing");

/* derived names: a particle's swing, 0x70 bytes: for each of the two swings
 * its offset, its angular speed and its phase */
struct Swing00e8e8b0 {       /* derived name */
    Float4A unknown0;        /* +0x0: cleared */
    Float4A offset[2];       /* +0x10 */
    Float4A angularSpeed[2]; /* +0x30 */
    Float4A phase[2];        /* +0x50 */
};

/* derived name: three draws of rand() */
static inline SwingVector00e8e8b0 randomVector()
{
    SwingVector00e8e8b0 value;
    value.x = rand();
    value.y = rand();
    value.z = rand();
    return value;
}

/* derived name: the inverse of a value away from zero, else zero */
static inline float inverseOf(float value)
{
    return (value > 1e-5f || value < -1e-5f) ? 1.0f / value : 0.0f;
}

/* derived name: the swing of particle `index` drawn from the emitter's swing
 * parameters (the object at +0x300): for each of the two, an amplitude and a
 * cycle each the parameter plus a random share of its range, the angular
 * speed 2 pi over the parameter's cycle where the drawn cycle is positive,
 * and a random phase within the drawn cycle */
// NONMATCHING: 881 bytes against 874 (3 compiles): the loop, the loads and the scaled ranges before
// the draws, the three draws of each vector then its arithmetic are the base's; the residual is the
// inverse of the cycle: the base divides in branches before the phase's draws and keeps the result in
// a callee-saved GPR (`vmovd r14d, xmm1`), the build keeps only the tests (`setb`/`seta`) and divides
// after the draws, which costs a spill slot (frame 0x58 against 0x48) and the stack slots' order
void FUN_00e8e8b0(Swing00e8e8b0 *swings, unsigned index, Object016be130 *emitter) /* derived name */
{
    if (!swings)
        return;
    const EmitterSwing *parameters = static_cast<EmitterSwing *>(emitter->reference300.get());
    Swing00e8e8b0 &swing = swings[index];
    for (int i = 0; i < 2; ++i) {
        const SwingVector00e8e8b0 amplitude = parameters->amplitude[i];
        const SwingVector00e8e8b0 cycle = parameters->cycle[i];
        const float rangeX = parameters->amplitudeRange[i].x / RAND_MAX;
        const float rangeY = parameters->amplitudeRange[i].y / RAND_MAX;
        const float rangeZ = parameters->amplitudeRange[i].z / RAND_MAX;
        const float cycleRangeX = parameters->cycleRange[i].x / RAND_MAX;
        const float cycleRangeY = parameters->cycleRange[i].y / RAND_MAX;
        const float cycleRangeZ = parameters->cycleRange[i].z / RAND_MAX;
        const SwingVector00e8e8b0 random = randomVector();
        const float offsetX = random.x * rangeX + amplitude.x;
        const float offsetY = random.y * rangeY + amplitude.y;
        const float offsetZ = random.z * rangeZ + amplitude.z;
        const SwingVector00e8e8b0 randomCycle = randomVector();
        const float drawnX = randomCycle.x * cycleRangeX + cycle.x;
        const float drawnY = randomCycle.y * cycleRangeY + cycle.y;
        const float drawnZ = randomCycle.z * cycleRangeZ + cycle.z;
        swing.offset[i].x = offsetX;
        swing.offset[i].y = offsetY;
        swing.offset[i].z = offsetZ;
        swing.offset[i].w = 0.0f;
        swing.angularSpeed[i] = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        const float inverseX = inverseOf(cycle.x);
        const float inverseY = inverseOf(cycle.y);
        const float inverseZ = inverseOf(cycle.z);
        const SwingVector00e8e8b0 randomPhase = randomVector();
        swing.phase[i].x = drawnX / RAND_MAX * randomPhase.x;
        swing.phase[i].y = drawnY / RAND_MAX * randomPhase.y;
        swing.phase[i].z = drawnZ / RAND_MAX * randomPhase.z;
        swing.phase[i].w = 0.0f;
        if (drawnX > 0.0f)
            swing.angularSpeed[i].x = inverseX * 6.28318531f;
        if (drawnY > 0.0f)
            swing.angularSpeed[i].y = inverseY * 6.28318531f;
        if (drawnZ > 0.0f)
            swing.angularSpeed[i].z = inverseZ * 6.28318531f;
    }
    swing.unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
}
