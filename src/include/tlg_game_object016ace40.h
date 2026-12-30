/* src/include/tlg_game_object016ace40.h: the class whose vtable is at
 * 0x16ace40 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016ACE40_H
#define TLG_GAME_OBJECT016ACE40_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_link0079ab40.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16ace40
 * (config/vtables.derived.base.txt, stored by FUN_00775ec0 FUN_00776130), derived from
 * Object00774560: slots 2 to 22 are the base's or override them.
 * Its own fields are traced only where its destructor FUN_00776130 tears them
 * down (the counted references at +0x138, +0x108, the Name at +0xfc), the others where its constructor FUN_00775ec0 sets
 * them (as Object016ad930's, whose constructor FUN_0079ab40 is the same). 0x170 bytes (`mov edi, 0x170` before operator new in its creator
 * FUN_00775d60). */
class Object016ace40 : public Object00774560 /* derived name */
{
  public:
    Object016ace40(const Name &name); /* FUN_00775ec0 */
    virtual ~Object016ace40();
    virtual void slot6(const Start00774760 *start); /* FUN_007762c0 */
    virtual void slot8(Start00774760 *pose);        /* FUN_00776bd0 */
    virtual void slot14(Pose0077bac0 *pose);        /* FUN_00777b10 */
    virtual void slot17(Pose0077bac0 *pose);        /* FUN_00777cb0 */

    void FUN_00776990(const PathPoint00b0bbf0 *point, const Float4A *position);

  private:
    Name namefc; /* +0xfc: released by the destructor (`mov eax, [rbx+0xfc]; shl 5`) */
    /* +0x100, +0x130: two links (tlg_game_link0079ab40.h), as
     * Object016ad930's: each reset by the constructor's body, its counted
     * reference emptied by compare-and-swap, the fields after it set; the
     * destructor releases the references (the pointer cleared, `cmp dword
     * [r+8], 0xdeadc0de`, the count dropped) */
    Link0079ab40 link100;
    Link0079ab40 link130;
    int unknown160;     /* +0x160: handed to the body's tracker by slot 17 */
    int unknown164;     /* +0x164: set to 1 by slot 6 (0x776961) */
    u8 unknown168[0x8]; /* the rest of the 0x170 bytes the creator allocates; not traced */
};

#endif
