/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7ba0.h"

/* derived name: an object the array below refers to: a pointer at +0x30
 * that the holder's destructor clears (`mov qword [rcx+0x30], 0`); the
 * rest is not traced */
class Child00beae10 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xc];
    Object016b9108 *owner; /* +0x30 */
};

// NONMATCHING: the base holds the array's emptying inlined (the loop over the references, then the block given
// back with no capacity); the module calls Array05943280<Ref00503fb0<Object016b9108>>::clear(), which has other
// callers, and the deleting destructor then inlines this one (leaf_00ae7530.cpp's residual)
Object016b7ba0::~Object016b7ba0()
{
    for (int i = 0; i < children.size(); ++i)
        static_cast<Child00beae10 *>(children.at(i).get())->owner = 0;
    children.clear();
}
