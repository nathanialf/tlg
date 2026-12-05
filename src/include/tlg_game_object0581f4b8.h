/* src/include/tlg_game_object0581f4b8.h: the object the pointer at
 * 0x581f4b8 holds, the check list's and the chain hanger gates' (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0581F4B8_H
#define TLG_GAME_OBJECT0581F4B8_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_types.h"

struct Entry008d9110; /* derived name */

/* derived names: one of the three chain hanger gates of the object the
 * pointer at 0x5938c40 holds, 0x1c bytes from +0x1f8: its name and the two
 * ratios the script functions below set */
struct ChainHangerGate008d69a0 { /* derived name */
    Name name;
    float unknown4;    /* +0x4: the rate of a rise toward the target */
    float unknown8;    /* +0x8: the rate of a fall toward the target */
    float unknownc;    /* +0xc: the factor's rise per unit of time */
    float ratioFactor; /* +0x10: "MC_SetChainHangerGate_Ratio_Factor" */
    float ratioTarget; /* +0x14: "MC_SetChainHangerGate_Ratio_Target" */
    float ratio;       /* +0x18 */

    /* the ratio moved toward the target by the square of the factor as it
     * was, times the time and the rate of the direction, never past the
     * target; the factor raised by its rate times the time, to at most 1 */
    float update(float time) /* derived name */
    {
        const float target = ratioTarget;
        const float factor = ratioFactor;
        const float rise = unknown4;
        const float fall = unknown8;
        const float raised = factor + time * unknownc;
        ratioFactor = raised < 1.0f ? raised : 1.0f;
        float value = ratio;
        if (target != value) {
            const float step = factor * factor * time;
            if (target > value) {
                value += step * rise;
                if (value > target)
                    value = target;
            } else {
                value -= step * fall;
                if (value < target)
                    value = target;
            }
        }
        ratio = value;
        return value;
    }
};

/* derived names: the object the pointer at 0x581f4b8 holds: the check
 * list's two sets ("ResetCheckList" swaps them, FUN_008db510), the one in
 * use at +0xe0 and the one before at +0xe4, each a list of names (+0xe8,
 * 0x18 bytes apart) and a list of arrays of counted references (+0x118),
 * every array handed out kept at +0xc8 (FUN_008e08e0); the log's entries at
 * +0x1d0 ("ClearEGLog", FUN_008d7c30); the chain hanger gates at +0x1f8.
 * One class over the four views of rounds before 811D (leaf_008d6720.cpp,
 * leaf_008d7c30.cpp, leaf_008db510.cpp, leaf_008d5e20.cpp), merged in round
 * 811D. */
struct Object0581f4b8 { /* derived name */

    /* the gate a name names, -1 for none */
    int findGate(const Name &name) const /* derived name */
    {
        for (int i = 0; i < 3; ++i)
            if (gates[i].name == name)
                return i;
        return -1;
    }

    /* the name taken by value (its copy made before the gates are compared:
     * `lock inc` at 0x8d6a29) */
    void setRatioFactor(Name name, float value) /* derived name */
    {
        const int i = findGate(name);
        if (i >= 0)
            gates[i].ratioFactor = value;
    }

    void setRatioTarget(Name name, float value) /* derived name */
    {
        const int i = findGate(name);
        if (i >= 0)
            gates[i].ratioTarget = value;
    }

    /* the lists' element: Array01343a80's copy 0x8e3910 (it stores the lock
     * word) makes them in FUN_008e36c0 */
    typedef Array01343a80<Ref00503fb0<Object016b9108>> List; /* derived name */

    u8 unknown0[0xc8];
    Array05943280<List> handedOut; /* +0xc8: every list handed out (FUN_008e08e0) */
    unsigned current;              /* +0xe0 */
    unsigned previous;             /* +0xe4 */
    Array05943280<Name> names[2];  /* +0xe8 */
    Array05943280<List> lists[2];  /* +0x118 */
    u8 unknown148[0x88];
    Entry008d9110 **unknown1d0; /* +0x1d0 */
    int unknown1d8;             /* +0x1d8: their count */
    u8 unknown1dc[0x1c];
    ChainHangerGate008d69a0 gates[3]; /* +0x1f8 */
};

extern Object0581f4b8 *D_581f4b8;

void FUN_008db510(Object0581f4b8 *list); /* derived name */
/* derived name: a copy of the list appended (leaf_008e36c0.cpp) */
void FUN_008e36c0(Array05943280<Object0581f4b8::List> *array, const Object0581f4b8::List &value);

#endif
