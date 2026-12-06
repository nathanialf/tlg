/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: a counted reference with 8 more bytes, not traced */
struct Entry016cdf20 {                /* derived name */
    Ref00503fb0<Object016b9108> held; /* +0x0: released by the owner's destructor */
    u8 unknown8[0x8];
};

/* derived names: the class whose vtable is at 0x16cdf20
 * (config/vtables.derived.base.txt, stored by FUN_01387430), over
 * Object016b9108 (slots 2 to 4 the base's). Its fields are traced only
 * where the destructor tears them down: a name at +0x224 and ten entries
 * of 16 bytes from +0x238 (destroyed one by one: the base's code has no
 * loop, where an array of them gives one), each a counted reference first, released last
 * to first. The rest is not traced. */
class Object016cdf20 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016cdf20();

  private:
    u8 unknown24[0x200];
    Name name224; /* +0x224 */
    u8 unknown228[0x10];
    Entry016cdf20 entry238; /* +0x238 */
    Entry016cdf20 entry248; /* +0x248 */
    Entry016cdf20 entry258; /* +0x258 */
    Entry016cdf20 entry268; /* +0x268 */
    Entry016cdf20 entry278; /* +0x278 */
    Entry016cdf20 entry288; /* +0x288 */
    Entry016cdf20 entry298; /* +0x298 */
    Entry016cdf20 entry2a8; /* +0x2a8 */
    Entry016cdf20 entry2b8; /* +0x2b8 */
    Entry016cdf20 entry2c8; /* +0x2c8 */
};

/* derived name: FUN_01387430, the base-object destructor (D2): the body is
 * empty; the members are released last to first, then the base's
 * destructor in line. FUN_01387410, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the
 * vtable. */
Object016cdf20::~Object016cdf20() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01387400(Object016cdf20 *self) /* derived name */
{
    self->Object016cdf20::~Object016cdf20();
}
