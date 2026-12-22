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

Object016b7ba0::~Object016b7ba0()
{
    for (unsigned i = 0; i < children.size(); ++i)
        static_cast<Child00beae10 *>(children.at(i).get())->owner = 0;
    children.clear();
}
