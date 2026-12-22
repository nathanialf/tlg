/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb9c8.h"
#include "tlg_game_object016cba00.h"

/* derived names: the types of Object016cba00 (leaf_007a2640.cpp) and of
 * Object016cb9c8 (leaf_007a24b0.cpp) */
extern Type00503fb0 *D_58187d8;
extern Type00503fb0 *D_58187d0;

/* derived names: what the two arguments have in common, a Name at +0x28;
 * their classes are not traced */
struct Named0072d250 { /* derived name */
    u8 unknown0[0x28];
    Name name28; /* +0x28 */
};

/* derived names: the object's list at +0x1c78, an Object016cb9c8 whose
 * array holds lists and groups (Object016cba00, each holding a list) */
struct Object0072d250 { /* derived name */
    u8 unknown0[0x1c78];
    Object016cb9c8 *list1c78; /* +0x1c78 */
};

/* derived name: the list of `list` that has the name of `named`, or null */
static inline Object016b9108 *findList(const Object016cb9c8 *list, const Named0072d250 *named)
{
    for (unsigned i = 0; i < list->record28.size(); ++i) {
        Object016b9108 *object = list->record28.at(i).get();
        if (object && object->isKindOf(D_58187d0)) {
            if (named->name28 == static_cast<Object016cb9c8 *>(object)->name24)
                return object;
        }
    }
    return 0;
}

/* derived names: the list named as `named` in the group named as `group`,
 * else the object's own list named so; null when there is none. Its caller
 * is FUN_0072d3d0. */
// NONMATCHING: single-unit the walks are calls (isKindOf is func_00503fb0.cpp's, inlined by the
// link). In a probe with that unit, round 912B: 98 of 105, 378 bytes for 378: the last loop only.
// The base reads the list once after `test rdx, rdx` and its block before the type (`mov rdi,
// [rdi+0x1c78]; ...; mov rdi, [rdi+0x28]; mov rbx, [rip+D_58187d0]`, 0x72d353); the build reads
// the type first, because the unit stage leaves the list a phi over the loop (read again after
// each call). With the list a local read once under `if (named)` the order is the base's, but
// the first part's exits skip the second null test and share the list (379 bytes). Wanted: the
// null test where it cannot be threaded and the list read once after it.
// Round 2158E: the walk in line (isKindOfInLine) gives the same 98; with it and `if (named) return
// findList(self->list1c78, named);` the last loop's reads are in the base's order and the exits still
// skip the test (379 bytes); the classes' cast() tests its answer again after each walk (383).
Object016b9108 *FUN_0072d250(Object0072d250 *self, const Named0072d250 *group,
                             const Named0072d250 *named) /* derived name */
{
    if (group && named) {
        const Object016cb9c8 *list = self->list1c78;
        for (unsigned i = 0; i < list->record28.size(); ++i) {
            Object016b9108 *object = list->record28.at(i).get();
            if (object && object->isKindOf(D_58187d8)) {
                Object016cba00 *found = static_cast<Object016cba00 *>(object);
                if (found->name24 == group->name28) {
                    if (Object016b9108 *result =
                            findList(static_cast<Object016cb9c8 *>(found->held28.get()), named))
                        return result;
                }
            }
        }
    }
    for (unsigned i = 0; named && i < self->list1c78->record28.size(); ++i) {
        Object016b9108 *object = self->list1c78->record28.at(i).get();
        if (object && object->isKindOf(D_58187d0)) {
            if (named->name28 == static_cast<Object016cb9c8 *>(object)->name24)
                return object;
        }
    }
    return 0;
}
