/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: the reader of an argument FUN_00c8c290 is asked (passed
 * through; leaf_00c8c290.cpp's) */
struct ArgumentReader00c8c290; /* derived name */

/* derived name: the class of the object found, over the reference's (the
 * value compared first, `cmp rcx, rbx`); not traced */
class Value00c91670 : public Object016b9108 /* derived name */
{
};

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

/* derived name: the object FUN_00c8c290 finds put into the reference */
void FUN_00c91670(ArgumentReader00c8c290 *reader, AtomicRef0045c470<Object016b9108> *reference)
{
    Object016b9108 *found;
    FUN_00c8c290(reader, &found);
    reference->set(found);
}
