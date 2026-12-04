/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object00be8af0.h"

/* derived names: a record without a vtable holding four counted
 * references from +0x8: the one at +0x20 is in the list of kind 3 of the
 * owner at +0x18. Its destructor (FUN_0069cee0, called by FUN_001f4f10,
 * FUN_00202800 and FUN_01337520) takes it out first; the other references'
 * classes are not traced. */
struct Record0069cee0 /* derived name */
{
    ~Record0069cee0();

    u8 unknown0[0x8];
    Ref00503fb0<Object016b9108> unknown8;  /* +0x8 */
    Ref00503fb0<Object016b9108> unknown10; /* +0x10 */
    Ref00503fb0<Object00be8af0> owner;     /* +0x18 */
    Ref00503fb0<Object016b9108> object;    /* +0x20 */
};

/* derived name: the object taken out of its owner's list of kind 3 when
 * there is an owner; then the references are released, last first */
Record0069cee0::~Record0069cee0()
{
    if (owner.get())
        owner.get()->remove(object.get(), 3);
}
