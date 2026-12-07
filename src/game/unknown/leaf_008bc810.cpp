/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016aff88.h"
#include "tlg_game_object016b00d0.h"

/* derived names: an object of the array at +0x40 that FUN_008b7080 walks:
 * two counted objects, one for each way of a breakable's callback (+0xb0
 * when it is set, +0xc0 when not) */
struct Object008bc810 { /* derived name */
    u8 unknown0[0xb0];
    Object016b9108 *unknownb0; /* +0xb0 */
    u8 unknownb8[0x8];
    Object016b9108 *unknownc0; /* +0xc0 */
};

/* derived names: the types of the two classes, left for Object016b9108's
 * constructor by their creators (FUN_008b2700, FUN_008c05b0) */
extern Type00503fb0 *D_581f030; /* Object016aff88's */
extern Type00503fb0 *D_581f050; /* Object016b00d0's */

/* derived names: the object Object016aff88 holds at +0x70, as far as this
 * file reads it: a name at +0x2c, handed out as a copy */
struct Target008bfc30 : Object016b9108 { /* derived name */
    u8 unknown24[0x8];
    Name name2c; /* +0x2c */

    Name targetName() const /* derived name */
    {
        return name2c;
    }
};

void FUN_008bffb0(const char *name, bool value, bool system, const char *string,
                  int flag); /* derived name */

/* derived names: whether the group takes the source: a group with no names
 * takes every source, else one whose held object's name is among them */
static inline bool accepts(const Object016b00d0 *group, const Object016aff88 *source)
{
    if (group->names().size() == 0)
        return true;
    for (int i = 0; i < group->names().size(); ++i)
        if (group->names().at(i) ==
            static_cast<Target008bfc30 *>(source->held().get())->targetName())
            return true;
    return false;
}

/* derived names: the breakable's callback for a name: the Object016aff88 the
 * name names (none: nothing is done); an object that is not an
 * Object016b00d0 has the script's callback (FUN_008bffb0) called with its own
 * name; a group that takes the source has it called with the name of each of
 * its objects at +0x28. FUN_008bc810 hands the object over by value. */
// NONMATCHING: draft (round 1284D, 4 compiles): 55/257, 892 bytes against 882 in a mini with
// func_00503fb0.cpp, func_00c14bc0.cpp and func_00cbb000.cpp; every block and call the base's in order.
// Left: (1) the base makes no tail call (FUN_008bffb0 on the other class's path, the last release's
// destroy and FUN_00c14bc0: cookbook 2126, an alloca whose address escaped at the unit stage; this build
// has none); (2) the two loops index with `movsxd` each pass in the base (the build widens the index);
// (3) the first loop's held object is null-tested again before its release in the base (here the read of
// +0x2c proves it). Its callers: FUN_008bc810, here (0x8bc867), which needs this body in its unit.
void FUN_008bfc30(const char *name, bool set, Ref00503fb0<Object016b9108> object,
                  int value) /* derived name */
{
    const Object016aff88 *source = findNamed<Object016aff88>(Name(Name::intern(name)), D_581f030);
    if (!source)
        return;
    Object016b9108 *target = object.get();
    if (!target->isKindOf(D_581f050)) {
        FUN_008bffb0(name, set, false, target->name.string(), value);
        return;
    }
    const Ref00503fb0<Object016b00d0> group(static_cast<Object016b00d0 *>(target));
    if (!accepts(group.get(), source))
        return;
    for (int i = 0; i < group.get()->records().size(); ++i)
        FUN_008bffb0(name, set, false, group.get()->records().at(i).get()->name.string(), value);
}

/* derived names: hands the object of the way the flag picks, when there is
 * one, to FUN_008bfc30 with the name, the flag and the value (FUN_008b7080
 * calls it with the string of a name) */
// NONMATCHING: 101/111, 416 bytes as the base (single unit and a mini with func_00503fb0.cpp,
// func_00c14bc0.cpp and func_00cbb000.cpp alike, round 1284D): with FUN_008bfc30's body in this unit the
// object is kept in r15 across the call and released with no reload and no null test, as the base. Left:
// the release's dead test after the call reads the count at the address the raise formed (`cmp [rbx]`)
// where the base forms it again (`cmp [r15+8]`, 0x8bc874; FUN_00c29c80 has this build's form), in both
// arms, and the thread flag's address (a call in the mini, `fs:` in the base: a mini fact). Round 1290D
// (one compile): FUN_008bfc30 reading the parameter's member at each use instead of a local taken first
// leaves it at 101/111 (the caller's release is forwarded r15 either way; reverted). Round 1566D (one
// compile, cookbook 6481): FUN_008bfc30 in a unit of its own (only declared here; mini with it,
// func_00503fb0.cpp, func_00c14bc0.cpp, func_00cbb000.cpp) gives the base's `cmp [r15+8]` in both arms
// (the reload is forwarded at the link, after FunctionAttrs there) but loses both tail calls (the
// release's `jmp [rax+0x10]` and `jmp FUN_00c14bc0`: TailCallElim runs only at stage 1 and sees the
// temporary escape into a declared callee). So the base's stage 1 knew the parameter nocapture (tails)
// but not readonly (no forwarding there); its stage 1 IR here is `nocapture readonly` (m.bc). Lead: what
// in the stage-1 body, as FunctionAttrs sees it after the inliner and before the SCC's simplification,
// blocks readonly (determinePointerReadAttrs, FunctionAttrs.cpp 413) without capturing. Reverted.
void FUN_008bc810(Object008bc810 *self, const char *name, bool set, int value) /* derived name */
{
    if (set) {
        if (self->unknownb0)
            FUN_008bfc30(name, true, Ref00503fb0<Object016b9108>(self->unknownb0), value);
    } else {
        if (self->unknownc0)
            FUN_008bfc30(name, false, Ref00503fb0<Object016b9108>(self->unknownc0), value);
    }
}
