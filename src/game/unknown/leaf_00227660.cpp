/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_simd.h"

/* derived names: the tick of the condors (FUN_013321b0's callee, the
 * record at +0x38 of the object at 0x57c9390): for each object of the
 * record's list at +0x28 (count at +0x30; the eighth next one prefetched)
 * that is active (+0x30) and whose state at +0x28 is neither stopped (bit
 * 7 of its +0x24) nor waiting with nothing at +0x48 (bit 6), an object of
 * the type D_5829020 points to has slot 20 called with the frame's time
 * (the float at +0x19c of the record at 0x5938c40) when it is above 0,
 * and, when it is also of the type D_57cc6c8 points to, the script function
 * "Ai2.Condor.PrepareTickPermanent" called with its +0x28, itself and the
 * time; one of the type D_57cbac0 points to has slot 19 called with the
 * time. Then "Ai2.CondorUtils.EnemyCondorTick" with the time. */
struct State00227660 { /* derived name */
    u8 unknown0[0x24];
    int flags; /* +0x24 */
    u8 unknown28[0x20];
    int unknown48; /* +0x48 */
};

class Object00227660 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5();                /* derived name; not traced */
    virtual void slot6();                /* derived name; not traced */
    virtual void slot7();                /* derived name; not traced */
    virtual void slot8();                /* derived name; not traced */
    virtual void slot9();                /* derived name; not traced */
    virtual void slot10();               /* derived name; not traced */
    virtual void slot11();               /* derived name; not traced */
    virtual void slot12();               /* derived name; not traced */
    virtual void slot13();               /* derived name; not traced */
    virtual void slot14();               /* derived name; not traced */
    virtual void slot15();               /* derived name; not traced */
    virtual void slot16();               /* derived name; not traced */
    virtual void slot17();               /* derived name; not traced */
    virtual void slot18();               /* derived name; not traced */
    virtual void tickEnemy(float time);  /* derived name: slot 19 */
    virtual void tickCondor(float time); /* derived name: slot 20 */

    u8 unknown24[0x4];
    State00227660 *state; /* +0x28 */
    int active;           /* +0x30 */
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x28];
    Object00227660 **objects; /* +0x28 */
    unsigned count;           /* +0x30 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x19c];
    float unknown19c; /* +0x19c: the frame's time */
};

/* derived names: a script call's argument, a 32-bit type code (1 an object,
 * 4 a number) and its value */
struct ScriptArgument00a2efa0 {
    void set(int type_, const void *object_) /* derived name */
    {
        type = type_;
        value.object = object_;
    }

    void set(int type_, float number_) /* derived name */
    {
        type = type_;
        value.number = number_;
    }

    int type;
    u8 unknown4[4];

    union {
        const void *object;
        float number;
    } value;
};

extern Object05938c40 *D_5938c40;
extern Type00503fb0 *D_5829020; /* derived name: the condor's type */
extern Type00503fb0 *D_57cbac0; /* derived name: the enemy's type */
extern Type00503fb0 *D_57cc6c8; /* derived name: the permanent condor's type */

int FUN_00a2efa0(const char *name, int count, const ScriptArgument00a2efa0 *arguments, int *result);

// NONMATCHING: the D98 limit (selnull DEREF), and this build unswitches the loop on the time's
// test (1029 bytes, base 661), where the base tests the time inside its one loop.
void FUN_00227660(Member057c9390_38 *member) /* derived name */
{
    const float time = D_5938c40->unknown19c;
    const unsigned count = member->count;
    for (int i = 0, ahead = 8; i < count; ++i, ++ahead) {
        if (ahead < count)
            _mm_prefetch(reinterpret_cast<const char *>(member->objects[ahead]), _MM_HINT_NTA);
        Object00227660 *object = member->objects[i];
        if (!object->active)
            continue;
        const State00227660 *state = object->state;
        if (state->flags & 0x80)
            continue;
        if ((state->flags & 0x40) && !state->unknown48)
            continue;
        if (object->isKindOf(D_5829020)) {
            if (time > 0.0f) {
                Object00227660 *condor = object->isKindOf(D_5829020) ? object : 0;
                condor->tickCondor(time);
            }
            if (object->isKindOf(D_57cc6c8)) {
                Object00227660 *permanent = object && object->isKindOf(D_57cc6c8) ? object : 0;
                ScriptArgument00a2efa0 arguments[3];
                arguments[0].set(1, permanent->state);
                arguments[1].set(1, permanent);
                arguments[2].set(4, time);
                int result = 0;
                FUN_00a2efa0("Ai2.Condor.PrepareTickPermanent", 3, arguments, &result);
            }
        } else if (object->isKindOf(D_57cbac0)) {
            if (time > 0.0f) {
                Object00227660 *enemy = object->isKindOf(D_57cbac0) ? object : 0;
                enemy->tickEnemy(time);
            }
        }
    }
    ScriptArgument00a2efa0 arguments[1];
    arguments[0].set(4, time);
    int result = 0;
    FUN_00a2efa0("Ai2.CondorUtils.EnemyCondorTick", 1, arguments, &result);
}
