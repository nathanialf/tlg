/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the types FUN_003d8aa0 looks for: the named object's, the
 * one its search stops at and the one whose children it goes down */
extern Type00503fb0 *D_58b6970;
extern Type00503fb0 *D_57fbe40;
extern Type00503fb0 *D_59381b0;

/* derived names: the named object of the type at 0x58b6970: the object its
 * search starts from at +0x58 */
class Holder003d8aa0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x58 - 0x24];
    Object016b9108 *start58; /* +0x58 */
};

/* derived names: an object of the type at 0x59381b0: its children at
 * +0x30, their count at +0x38 (`cmp [r15+0x38], ecx; jle`) */
class Group003d8aa0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x30 - 0x24];
    Object016b9108 **children30; /* +0x30 */
    int count38;                 /* +0x38 */
};

/* derived name: the caller, of which only the child index at +0x788 is
 * read (`movsxd rcx, [r12+0x788]`) */
struct Owner003d8aa0 { /* derived name */
    u8 unknown0[0x788];
    int index788; /* +0x788 */
};

// NONMATCHING: 444 bytes against 432; round 620E's control for selnull-01: the named object's
// walk and its found pointer tested after the loop (`test r15, r15; je`, no flag) are the base's
// under the installed compiler and under selnull-01 alike. Left: the search's loop. The base
// has one copy of the type walk for 0x57fbe40, the first compare made again at the loop's end
// (the header block alone duplicated); the build has two whole copies (the unit's LoopRotate
// copies the out-of-line isKindOf call, and the link inlines both). Model, not compiled: the
// walk was inline at the unit stage in the base's source.
/* derived name: from the object the name names, when it is of the type at
 * 0x58b6970, down through the children at the owner's index of each object
 * of the type at 0x59381b0 to the first of the type at 0x57fbe40, which is
 * appended to `found`; nothing is appended when the index is past a group's
 * children or an object is of neither type */
void FUN_003d8aa0(Owner003d8aa0 *owner, const Name &name,
                  Array05943280<Object016b9108 *> &found) /* derived name */
{
    Holder003d8aa0 *holder = findNamed<Holder003d8aa0>(name, D_58b6970);
    if (!holder)
        return;
    Object016b9108 *object = holder->start58;
    const int index = owner->index788;
    while (!object->isKindOf(D_57fbe40)) {
        if (!object->isKindOf(D_59381b0))
            return;
        Group003d8aa0 *group = static_cast<Group003d8aa0 *>(object);
        if (index >= group->count38)
            return;
        object = group->children30[index];
    }
    found.push(object);
}
