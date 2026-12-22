/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016a8178.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016b2930.h"
#include "tlg_game_record00228980.h"
#include "tlg_simd.h"

/* derived names: a script call's argument, 16 bytes: a 32-bit type code at
 * +0x0 and its value at +0x8 (leaf_002dc440.cpp's) */
struct ScriptArgument00a2efa0 {
    void set(int type_, void *pointer) /* derived name */
    {
        type = type_;
        value.pointer = pointer;
    }

    void set(int type_, float number) /* derived name */
    {
        type = type_;
        value.number = number;
    }

    int type;
    u8 unknown4[4];

    union {
        void *pointer;
        float number;
    } value;
};

/* calls the script function its name gives with count arguments, its int
 * result through the last pointer; nonzero on success (FUN_00b10da0). */
int FUN_00a2efa0(const char *name, int count, const ScriptArgument00a2efa0 *arguments, int *result);

extern Type00503fb0 *D_57cbac0; /* derived name: CondorLightAi2Ext's type (func_002dc830.cpp) */

/* derived names: the components' tick before the script's (FUN_013321b0 and
 * FUN_00207e70 end with it), over the record at +0x38 of the object at
 * 0x57c9390: each component that takes part (FUN_002283a0's test; the one
 * eight places on fetched ahead, `prefetchnta`) and is an Ai2Ext gets slot
 * 20 with the frame's time when that is above 0, and, when it is a
 * CondorAi2Ext, the script function "Ai2.Condor.PrepareTickPermanent" is
 * called with its node, itself and the time; a CondorLightAi2Ext gets slot
 * 19 with the time instead. Then "Ai2.CondorUtils.EnemyCondorTick" with the
 * time. The condor's kind test has its walk in line and its cast its own
 * compare (tlg_game_object016b9108.h's isKindOfInLine and isA): the cast's
 * walk starts at the parent on the first one's match and tests the object
 * for null on that way alone (0x2277f6 to 0x227800) */
void FUN_00227660(Record00228980 *record) /* derived name */
{
    const float time = D_5938c40->unknown19c;
    const unsigned count = record->components.size();
    for (unsigned i = 0, ahead = 8; i < count; ++i, ++ahead) {
        if (ahead < count)
            _mm_prefetch(reinterpret_cast<const char *>(record->components.at(ahead)),
                         _MM_HINT_NTA);
        Object016a9990 *component = record->components.at(i);
        const Object016b85e0 *node = component->node;
        if (component->unknown30 && !(node->unknown24 & 0x80) &&
            (!(node->unknown24 & 0x40) || node->children.size())) {
            if (component->isKindOf(D_5829020)) {
                if (time > 0.0f) {
                    Object016b2930 *ai = component && component->isKindOf(D_5829020)
                                             ? static_cast<Object016b2930 *>(component)
                                             : 0;
                    ai->slot20(time);
                }
                if (component->isKindOfInLine(D_57cc6c8)) {
                    Object016a8430 *condor = component && isA(component, D_57cc6c8)
                                                 ? static_cast<Object016a8430 *>(component)
                                                 : 0;
                    ScriptArgument00a2efa0 arguments[3];
                    arguments[0].set(1, condor->node);
                    arguments[1].set(1, condor);
                    arguments[2].set(4, time);
                    int result = 0;
                    FUN_00a2efa0("Ai2.Condor.PrepareTickPermanent", 3, arguments, &result);
                }
            } else if (component->isKindOf(D_57cbac0)) {
                if (time > 0.0f) {
                    Object016a8178 *light = component && component->isKindOf(D_57cbac0)
                                                ? static_cast<Object016a8178 *>(component)
                                                : 0;
                    light->slot19(time);
                }
            }
        }
    }
    ScriptArgument00a2efa0 arguments[1];
    arguments[0].set(4, time);
    int result = 0;
    FUN_00a2efa0("Ai2.CondorUtils.EnemyCondorTick", 1, arguments, &result);
}
