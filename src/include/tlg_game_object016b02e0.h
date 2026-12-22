/* src/include/tlg_game_object016b02e0.h: the class whose vtable is at 0x16b02e0,
 * the one object the pointer at 0x581f4b8 holds, the check list's and the
 * chain hanger gates' (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016B02E0_H
#define TLG_GAME_OBJECT016B02E0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01367090.h"
#include "tlg_game_object0135f9e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b0448.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_rigidbodyext.h"

class Object016b0408; /* tlg_game_object016b0408.h: "MissionImpulse" */

/* derived names: an entry of the log at +0x1d0 of Object016b02e0
 * ("ClearEGLog" hands each to FUN_008d9110), a counted object (the
 * destructor drops each reference, `cmp dword [r+8], 0xdeadc0de`): a word
 * at +0x28 FUN_008d9110 clears and its nodes, a locked array of counted
 * references at +0x30 (the lock at +0x44, 0x8d913a), each handed to
 * FUN_00c57220 */
class Entry008d9110 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    int unknown28; /* +0x28 */
    u8 unknown2c[0x4];
    Array01343a80<Ref00503fb0<Object016b85e0>> nodes; /* +0x30 */
};

void FUN_008d9110(Entry008d9110 *entry); /* derived name */

/* derived names: the classes of the objects the arrays at +0x168 and
 * +0x1b0 of Object016b02e0 hold, over the root (not traced): the destructor
 * tears each array down in line, an instantiation of its own (with one
 * class for both, the two teardowns are one function, called twice) */
class Item016b02e0_168 : public Object016b9108 /* derived name */
{
  public:
    /* read by "MC_IsReadyAll_OnRegion" (FUN_008d7aa0): an item with +0x30
     * set and +0x50 below zero is not ready (`cmp dword [rbx+0x30], 0`,
     * `cmp dword [rbx+0x50], 0; js` at 0x8d7bb7) */
    u8 unknown24[0xc];
    int unknown30; /* +0x30 */
    u8 unknown34[0x14];
    /* +0x48: set to 1 on each object of the array by the task's run when
     * it is resumed with 4 (`mov dword [rcx+0x48], 1` at 0x8d33e3) */
    int unknown48;
    u8 unknown4c[4];
    int unknown50; /* +0x50 */
};

class Item016b02e0_1b0 : public Object016b9108 /* derived name */
{
};

/* derived names: one contact of an impulse's record below, 0x1c bytes:
 * the point, the normal and the overlap ("GetImpulse" copies each into the
 * MissionImpulse's contact_points, contact_normals and overlap) */
struct Contact016b02e0_b0 { /* derived name */
    float point[3];         /* +0x0 */
    float normal[3];        /* +0xc */
    float overlap;          /* +0x18 */
};

/* derived names: an element of the array at +0xb0 of Object016b02e0, 0xa8
 * bytes (`imul r13, rbx, 0xa8`): an impulse's record between two bodies,
 * its pair of references at +0x8 (Object01367090's destructor, called),
 * each to a component whose node's RigidBodyExt "GetImpulse"
 * (FUN_008d3550) hands out, and its names at +0x4 and +0x0 released by the
 * destructor, in that order; the fields from +0x18 are the ones GetImpulse
 * copies into the MissionImpulse, in its order. It has no constructor of
 * its own: a local one has its names and references alone made empty
 * (FUN_008d9620, 0x8d9f87 to 0x8d9f9a) */
struct Entry016b02e0_b0 {           /* derived name */
    Name name0;                     /* +0x0 */
    Name name4;                     /* +0x4 */
    Object01367090 pair8;           /* +0x8 */
    int attributeA;                 /* +0x18 */
    int attributeB;                 /* +0x1c */
    int unknown20;                  /* +0x20: zero for a new manifold */
    Contact016b02e0_b0 contacts[4]; /* +0x24 */
    unsigned numContacts;           /* +0x94 */
    float impulses[4];              /* +0x98 */
};

/* derived names: an element of the array at +0x250 of Object016b02e0, 16
 * bytes (`shl rax, 4`): only its reference at +0x8 is released by the
 * destructor */
struct Entry016b02e0_250 { /* derived name */
    u64 unknown0;
    Ref00503fb0<Object016b9108> reference8; /* +0x8 */
};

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

/* derived names: the class whose vtable is at 0x16b02e0
 * (config/vtables.derived.base.txt, stored by FUN_008d19c0 FUN_008d2560), 0x268 bytes
 * (`mov edi, 0x268` before operator new in its creator FUN_008c2460),
 * derived from Object016c81c0 (its constructor 0x8d19c0 first calls
 * 0xd68470, that class's constructor). The one object the pointer at
 * 0x581f4b8 holds: its destructor FUN_008d2560 (leaf_008d2560.cpp) clears
 * that pointer. The check list's two sets ("ResetCheckList" swaps them,
 * FUN_008db510), the one in use at +0xe0 and the one before at +0xe4, each
 * a list of names (+0xe8, 0x18 bytes apart) and a list of arrays of counted
 * references (+0x118), every array handed out kept at +0xc8 (FUN_008e08e0);
 * the log's entries at +0x1d0 ("ClearEGLog", FUN_008d7c30); the chain
 * hanger gates at +0x1f8. One class over the four views of rounds before
 * 811D (leaf_008d6720.cpp, leaf_008d7c30.cpp, leaf_008db510.cpp,
 * leaf_008d5e20.cpp), merged in round 811D as Object0581f4b8 and named
 * after its vtable in round 1061C (the destructor's fields at the same
 * offsets). Every array has its lock: the constructor makes each one's word
 * at +0x14 free (0x8d1a45, 0x8d1a7f and nine more to 0x8d1d6c). */
class Object016b02e0 : public Object016c81c0 /* derived name */
{
  public:
    Object016b02e0(const Name &name); /* 0x8d19c0, its row named after it (D15) */
    virtual ~Object016b02e0();
    /* slot 6 (0x16b0320): FUN_008d31e0 (leaf_008d31e0.cpp) */
    virtual int run(int argument, int resume);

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

    /* the lists kept by name: what "F:<name> | EXT_REC:RigidBodyExt" reads
     * in (FUN_008e08e0, 0x8e0aa5), each element compared with the bodies of
     * an impulse's pair (0x8d40ac): the typed layer, its destructor the
     * shared 0x134f620 (0x8d2031, 0x8d2d31, 0x8db58e) */
    typedef RefArray0134f620<RigidBodyExt> Bodies; /* derived name */

    Ref00503fb0<Object016b9108> reference98; /* +0x98 */
    Ref00503fb0<Object016b9108> referencea0; /* +0xa0 */
    /* +0xa8: the MissionImpulse "GetImpulse" fills (FUN_008d3550); not
     * made by the constructor (null) */
    Object016b0408 *impulse;
    Array01343a80<Entry016b02e0_b0> entriesb0; /* +0xb0 */
    Array01343a80<Bodies> handedOut;           /* +0xc8: every list handed out (FUN_008e08e0) */
    unsigned current;                          /* +0xe0 */
    unsigned previous;                         /* +0xe4 */
    Array01343a80<Name> names[2];              /* +0xe8 */
    Array01343a80<Bodies> lists[2];            /* +0x118 */
    Ref00503fb0<Object016b9108> reference148;  /* +0x148 */
    Ref00503fb0<Object016b9108> reference150;  /* +0x150 */
    Ref00503fb0<Object016b9108> reference158;  /* +0x158 */
    /* a blend from the one of +0x150 to the one of +0x158 (FUN_008d9620:
     * the seconds since raised to at most the time it takes, 0x8da398 to
     * 0x8da3c7, the turn at their ratio) */
    float blendTime;    /* +0x160: derived name */
    float blendElapsed; /* +0x164: derived name */
    /* +0x168: with its lock at +0x17c (cleared by the constructor at
     * 0x8d1bca, taken by the run at 0x8d32ff and by FUN_008d7aa0,
     * `lock cmpxchg [r15+0x17c]` at 0x8d7ace) */
    Array01343a80<Ref00503fb0<Item016b02e0_168>> items168;
    Array01343a80<Ref00503fb0<Object016b9108>> references180; /* +0x180 */
    Array01343a80<Ref00503fb0<Object016b9108>> references198; /* +0x198 */
    Array01343a80<Ref00503fb0<Item016b02e0_1b0>> items1b0;    /* +0x1b0 */
    /* +0x1c8: the music's object, made by the constructor (0xd8 bytes,
     * 0x8d1fc4) and deleted through its virtual destructor by the
     * destructor, after FUN_008eb740 */
    Object016b0448 *object1c8;
    Array01343a80<Ref00503fb0<Entry008d9110>> entries1d0; /* +0x1d0: the log */
    /* +0x1e8: the spin lock over the search list at +0x1f0
     * ("SearchObjectCpp_Clear", FUN_008d5650: `lock cmpxchg [rcx+0x1e8]`
     * at 0x8d567e) */
    Lock059458a4 lock1e8;
    u8 unknown1ec[0x4];
    /* +0x1f0: the search list ("SearchObjectCpp" appends to it with
     * FUN_0135f9e0 at 0x8d5130) */
    Ref00503fb0<Object0135f9e0> reference1f0;
    ChainHangerGate008d69a0 gates[3]; /* +0x1f8 */
    u8 unknown24c[0x4];
    Array01343a80<Entry016b02e0_250> entries250; /* +0x250 */
};

extern Object016b02e0 *D_581f4b8;

void FUN_008db510(Object016b02e0 *list); /* derived name */
/* derived name: a copy of the list appended (leaf_008e36c0.cpp) */
void FUN_008e36c0(Array05943280<Object016b02e0::Bodies> *array,
                  const Object016b02e0::Bodies &value);

#endif
