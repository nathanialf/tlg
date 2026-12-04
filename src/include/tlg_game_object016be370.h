/* src/include/tlg_game_object016be370.h: the class whose vtable is at
 * 0x16be370 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BE370_H
#define TLG_GAME_OBJECT016BE370_H

#include "tlg_game_buffer00d650e0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived name: the object the reference at +0x38 of the class below holds:
 * a buffer at +0x28 (tlg_game_buffer00d650e0.h), reset by FUN_00e97d70
 * before the reference is emptied. The rest is not traced. */
class Object00e97d70 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Buffer00d650e0 buffer28; /* +0x28 */
};

/* derived names: the class whose vtable is at 0x16be370
 * (config/vtables.derived.base.txt), derived from Object016b9108: a counted
 * reference at +0x38 and two names at +0x40 and +0x44, released after its
 * destructor's body has called FUN_00e97d70 on the object, and a pointer
 * at +0x50 that FUN_00e97d70 clears. FUN_00e97e90, slot 1, is the deleting
 * destructor. The other fields are not traced. */
class Object016be370 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016be370();

    u8 unknown24[0x14];
    /* +0x38: emptied by compare and swap (FUN_00e97d70: `lock cmpxchg`
     * with 0 at 0xe97e0a), dropped the plain way by the destructor */
    AtomicRef0045c470<Object00e97d70> held38;
    Name name40; /* +0x40 */
    Name name44; /* +0x44 */
    u8 unknown48[0x8];
    void *pending50; /* +0x50: cleared where it is set (0xe97d7a); its object is not traced */
};

/* derived name: the object emptied: the pointer at +0x50 cleared, the
 * buffer of the object the reference holds reset, the reference emptied
 * (leaf_00e97d70.cpp; the destructor calls it, 0xe97bf7) */
void FUN_00e97d70(Object016be370 *object);

#endif
