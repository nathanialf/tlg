/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00cbdb30.h"

/* derived name: the class of the value given, over the reference's (the
 * value compared first, `cmp rsi, rbx`); not traced */
class Value00cbdeb0 : public Object016b9108 /* derived name */
{
};

/* derived name: the value put into the reference, then FUN_00cbd9b0 on the
 * object as a tail call (FUN_0020d8c0 calls it twice) */
void FUN_00cbdeb0(Object00cbdb30 *object, Value00cbdeb0 *value) /* derived name */
{
    object->held238.set(value);
    FUN_00cbd9b0(object);
}
