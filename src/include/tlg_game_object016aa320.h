/* src/include/tlg_game_object016aa320.h: the class whose vtable is at 0x16aa320
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA320_H
#define TLG_GAME_OBJECT016AA320_H

#include "tlg_game_array.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a96d0.h"
#include "tlg_game_object016aa0d0.h"

/* derived names: the three names the destructor takes its links out
 * under, defined with the type's other names in func_004bace0.cpp */
extern Name D_57d84f4;
extern Name D_57d84f8;
extern Name D_57d84fc;

/* derived names: an element of the array at +0x5d0 of SoldierTargetPlayer, 32
 * bytes (`shl rcx, 5`), a Name first; the rest not traced */
struct Entry016aa320 { /* derived name */
    Name name;         /* +0x0 */
    u8 unknown4[0x1c];
};

/* registered as "SoldierTargetPlayer" (0x496d95): the class whose vtable is at 0x16aa320
 * (config/vtables.derived.base.txt, stored by FUN_004b7d80 FUN_004b8390), 0x5f0 bytes
 * (`mov edi, 0x5f0` before operator new in its creator FUN_004b7c20),
 * derived from SoldierTarget (its constructor stores that class's vtable
 * first); slots 6, 9 and 11 are its own too (0x40b0, 0x4b8c60, 0x4ba5f0), not declared here. Its constructor
 * FUN_004b7d80 is not written. Its complete destructor FUN_004b8390 takes
 * the held object's two links out and empties the reference, then the
 * members' destructors run last first and the base's as a tail call;
 * FUN_004b8b00, slot 1, is the deleting one. The destructor is the class's
 * key function, so its file (leaf_004b8390.cpp) emits the vtable. */
class SoldierTargetPlayer : public SoldierTarget
{
  public:
    SoldierTargetPlayer(const Name &name); /* FUN_004b7d80 */
    virtual ~SoldierTargetPlayer();
    int slot7() const;             /* FUN_004ba620: one point */
    Float4 slot8(int index) const; /* FUN_004ba630: the point at +0xa0 */
    /* FUN_004b8b20 (leaf_004b8b20.cpp): the player held at +0x4e0, its node
     * handed to setNode(), then six points set to its position and one to
     * its direction */
    void setPlayer(Object016a96d0 *player); /* derived name */

    /* the player's joint of the name, or its node without the model or the joint (0x43c67b to
     * 0x43c71d in FUN_0043c530, 0x45550b to 0x4555b0 in FUN_004553c0) */
    Object016b85e0 *jointOrEntity(const Name &name) const /* derived name */
    {
        const Skeleton0148a5e0 skeleton = {
            static_cast<const Object016a96d0 *>(reference4e0.get())->model()};
        if (skeleton.model) {
            const s16 index = skeleton.jointIndex(name);
            if (index >= 0)
                return skeleton.model->joints.at(index).get();
        }
        return entity.get();
    }

    /* +0x60 to +0xff: points set by setPlayer(), each a 16-byte aligned
     * copy (0x4b8c08 on) */
    Float4A unknown60; /* +0x60 */
    /* +0x70, +0x80: the upper and the lower by their y (FUN_004560f0 places
     * the soldier's height between them) */
    Float4A upper;     /* derived name */
    Float4A lower;     /* derived name */
    Float4A unknown90; /* +0x90 */
    Float4A unknowna0; /* +0xa0: the point slot 8 hands back */
    u8 unknownb0[0x30];
    Float4A unknowne0; /* +0xe0 */
    Float4A unknownf0; /* +0xf0 */
    u8 unknown100[0x4e0 - 0x100];
    /* +0x4e0: the player ("PlayerAi2Ext"), set by setPlayer() */
    AtomicRef0045c470<Object016b9108> reference4e0;
    Name name4e8; /* +0x4e8: FUN_004ba970 compares it with the name at 0x57d85a4 */
    u8 unknown4ec[0x4];
    Array05943280<Name> names4f0; /* +0x4f0 */
    Array05943280<Name> names508; /* +0x508 */
    Array05943280<Name> names520; /* +0x520 */
    Array05943280<Name> names538; /* +0x538 */
    Array05943280<Name> names550; /* +0x550 */
    Name name568;                 /* +0x568: a node's name (FUN_004ba970) */
    u8 unknown56c[0x590 - 0x56c];
    float unknown590; /* +0x590: a speed or a time (FUN_0043c7b0 compares it with 1.8) */
    u8 unknown594[0x5a1 - 0x594];
    bool unknown5a1; /* +0x5a1: FUN_00ac8170 goes on only while it is set (0xac8995) */
    u8 unknown5a2;   /* +0x5a2: compared with 1 (FUN_00ac8170, 0xaca9bd) */
    u8 unknown5a3[0x5a8 - 0x5a3];
    int unknown5a8; /* +0x5a8: FUN_00abf840 takes the player as held while it is not 0 */
    int unknown5ac; /* +0x5ac: FUN_00468e60 pushes whether it is 1 */
    u8 unknown5b0[0x5b8 - 0x5b0];
    /* +0x5b8: FUN_00ad1cc0 compares its name with a component's node's */
    AtomicRef0045c470<Object016b9108> reference5b8;
    AtomicRef0045c470<Object016b9108> reference5c0; /* +0x5c0 */
    /* +0x5c8: the linked object, its two links taken out by the destructor */
    AtomicRef0045c470<Object016bdb18> linked5c8;
    Array05943280<Entry016aa320> entries5d0; /* +0x5d0 */
    u8 unknown5e8[0x8];
};

/* the target's position `time` ahead, moved by the mean of its last velocities
 * (0x4ba640; not written) */
Float4A FUN_004ba640(const SoldierTargetPlayer *target, float time, float window);

/* true when the Name at +0x4e8 is the one at 0x57d85a4, else false when the
 * Name at +0x568 is empty or names a node with a soldier's component while
 * the game's int at +0xe8 of its record at +0x900 is 0 (leaf_004ba970.cpp) */
bool FUN_004ba970(const SoldierTargetPlayer *self);

#endif
