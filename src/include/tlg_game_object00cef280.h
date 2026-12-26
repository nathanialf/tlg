/* src/include/tlg_game_object00cef280.h: the class whose vtable is at
 * 0x16b9850, a base (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT00CEF280_H
#define TLG_GAME_OBJECT00CEF280_H

#include "tlg_types.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_listslot.h"

class Object00cef280;

/* derived names: what the object is made for, a counted object (the
 * callback motor's function holds a reference to it, FUN_00e98da0): the
 * forces at +0x38, its kind at +0x40 (0 to 3, the derived constructor's
 * switch: the motor's type), its object at +0x48 and the motor's
 * parameters from +0x50. The registrations name it ConstraintMotor (0x50
 * bytes, its parent the root's name at 0x5949950, as EntityExt's; fields
 * "minForce" +0x38, "maxForce" +0x3c, "type" +0x40; c1537/regs.txt:7921):
 * a root object, whose bit 1 of +0x16 and flags at +0x20 FUN_00ce4970
 * tests and sets (0xce49f6, 0xce4a11, 0xce4c19) */
struct Target00ea8480 : Object016b9108 { /* derived name */
    u8 unknown24[0x14];
    float minForce; /* +0x38 */
    float maxForce; /* +0x3c */
    int kind;       /* +0x40 */
    u8 unknown44[0x4];
    Object00cef280 *unknown48; /* +0x48 */
    float unknown50;           /* +0x50 */
    float unknown54;           /* +0x54 */
    float unknown58;           /* +0x58 */
    float unknown5c;           /* +0x5c */
};

/* derived names: the object's place in its owner's list
 * (tlg_game_listslot.h) is this class's base without virtual functions,
 * laid out after its vptr (+0x8 and +0x10): its constructor runs before the
 * class's vptr store (`mov dword [rbx+8], -1; mov qword [rbx+0x10], 0`,
 * then `mov [rbx], rax` at 0xeb1197), where the other bases of the
 * factory's objects hold it as a member (their vptr stored first). The
 * owner sets it when it appends the object made by slot 9 (FUN_00ce4970,
 * 0xce4b37); FUN_013b05f0 takes the object out of its list. */

/* derived name: the class of the four bytes at +0x1c of Object00cef280, which its
 * constructor (0xeb1188 to 0xeb11ab) leaves as they are; its destructor is
 * defined in another unit (leaf_00ce53a0.cpp, beside the list slot's), empty */
struct Member00cef280 { /* derived name */
    ~Member00cef280();

    u32 unknown0;
};

/* derived names: a class whose vtable is at 0x16b9850 (stored by FUN_00cef280
 * FUN_00eb1170 FUN_00eb13f0): slot 0, FUN_00cef280, the complete destructor,
 * slot 1, FUN_00cef290, the deleting one (operator delete of the object). The
 * complete destructor stores the vptr and returns: the destructor of its
 * member at +0x1c is defined in another unit, so the store stays, and the
 * empty call goes after the link (docs/DECISIONS-2.md D107, the second use).
 * The slot, a base here, does not keep the store as the other classes'
 * member does (clang 3.7.1 CanSkipVTablePointerInitialization,
 * CGClass.cpp:1356, reads the class's own fields, not its bases). The
 * deleting destructor is the same either way:
 * dead store elimination drops the vptr store before operator delete. The
 * constructor, inlined in Object016be818's (FUN_00eb1170), sets +0x8 to -1 and
 * +0x10 to null, takes the target's kind and the target and links the target
 * back to the object, all before the derived vptr's store (the kind read
 * after this class's vptr store, which so stays). */
class Object00cef280 : public ListLink<Object00cef280> /* derived name */
{
  public:
    explicit Object00cef280(Target00ea8480 *target) : kind(target->kind), target(target)
    {
        target->unknown48 = this;
    }

    virtual ~Object00cef280();

    /* the target's link and this object's dropped together (0x13b0616) */
    void detach() /* derived name */
    {
        if (target) {
            target->unknown48 = 0;
            target = 0;
        }
    }

    int kind; /* +0x18: the target's kind */
    Member00cef280 unknown1c;
    Target00ea8480 *target; /* +0x20 */
};

#endif
