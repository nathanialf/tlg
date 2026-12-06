/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_referenced.h"

/* derived names: the base whose vtable is at 0x16b97f8 (leaf_00cef230.cpp,
 * its destructor defined empty there; the fields from leaf_00cef250.cpp) */
class Object00cef230 /* derived name */
{
  public:
    virtual ~Object00cef230();

    u8 unknown8[0x30 - 8];
    u32 unknown30;
};

/* derived name: the object held at +0x38, destroyed through slot 0 of its
 * vtable (the complete destructor) before its block is released */
class Held00eadb60 /* derived name */
{
  public:
    virtual ~Held00eadb60();
};

/* derived names: the class whose vtable is at 0x16be768
 * (config/vtables.derived.base.txt, stored by FUN_00eadb60 only). Its
 * complete destructor FUN_00eadb60 destroys the object at +0x38 and releases
 * its block, releases the block at +0x40, then the two referenced objects at
 * +0x68 and +0x60 (tlg_game_referenced.h), and runs its base's destructor
 * (the base's vtable stored). FUN_00eadc90, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. The
 * members between +0x48 and +0x60 are not traced. */
class Object016be768 : public Object00cef230 /* derived name */
{
  public:
    virtual ~Object016be768();

  private:
    Held00eadb60 *held38; /* +0x38 */
    void *block40;        /* +0x40 */
    u8 unknown48[0x18];
    Referenced00eaaec0 *reference60; /* +0x60 */
    Referenced00eaaec0 *reference68; /* +0x68 */
};

// NONMATCHING: the complete destructor only (the deleting one is equal): single-unit the
// two block releases are calls of FUN_00ebf3f0 (inlined in the module) and the base's
// destructor a tail call; the base's vptr store after the releases is the open residual of
// leaf_00eab2a0.cpp (its empty destructor stores nothing).
Object016be768::~Object016be768()
{
    held38->~Held00eadb60();
    FUN_00ebf3f0(held38);
    FUN_00ebf3f0(block40);
    reference68->removeReference();
    reference60->removeReference();
}
