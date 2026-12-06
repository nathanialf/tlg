/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0096a0a0.h"
#include "tlg_game_object009690d0.h"

extern Name D_5821a14;          /* func_0096a490.cpp */
extern Type00503fb0 *D_5989e80; /* derived name: the nodes' type */

/* derived names: what the array at +0x30 of Object0096a0a0 refers to,
 * seen from FUN_00969e90: five objects, one for each of the target's
 * arrays (+0x40 also the second for the array at +0x200 in mode 3, +0x48
 * in mode 4) */
class Entry00969e90 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x1c];
    Value009690d0 *value40; /* +0x40 */
    Value009690d0 *value48; /* +0x48 */
    Value009690d0 *value50; /* +0x50 */
    Value009690d0 *value58; /* +0x58 */
    Value009690d0 *value60; /* +0x60 */
};

/* the slot of the base at +0x20 (its thunk 0x96a090): nothing without
 * entries; else the object's mode set from this one's (2 to 4 give 1 to
 * 3, the last two raising the target's count at +0x2b8), the target's
 * arrays sized to the entries, then for each entry its objects put in the
 * target's five arrays, the node D_5821a14 names (of the type at
 * 0x5989e80) in the one at +0x200, and in modes 3 and 4 a second object in
 * that one (mode 4's slot cleared when the entry has none: the two calls
 * are one in the base, by the back end's tail merge, which leaves the
 * base's own redundant test at 0x96a03b to 0x96a045, `mov rsi, [r12+0x48];
 * test rsi, rsi; jne; xor esi, esi`, before the one call at 0x96a04c: a
 * single call with the value as it is gives no test). kindOf (func_00503fb0.cpp) is inlined only in the
 * game's module: single-unit it stays a call. */
int Object0096a0a0::slot0(Object009690d0 *object)
{
    if (unknown30.size() == 0)
        return 0;
    switch (mode48) {
    case 4:
        if (object->target) {
            ++object->target->unknown2b8;
            object->state18 = 3;
        }
        break;
    case 3:
        if (object->target) {
            ++object->target->unknown2b8;
            object->state18 = 2;
        }
        break;
    case 2:
        if (object->target)
            object->state18 = 1;
        break;
    default:
        if (object->target)
            object->state18 = 0;
        break;
    }
    if (object->target)
        FUN_00cca460(object->target, unknown30.size());
    Value009690d0 *node = findNamed<Value009690d0>(D_5821a14, D_5989e80);
    for (unsigned i = 0; i < unknown30.size(); ++i) {
        Entry00969e90 *entry = static_cast<Entry00969e90 *>(unknown30.at(i).get());
        if (!entry)
            continue;
        FUN_009690d0(object, entry->value40, i);
        FUN_00969330(object, entry->value50, i);
        FUN_00969250(object, node, i);
        FUN_009694b0(object, entry->value58, i);
        FUN_00969670(object, entry->value60, i);
        if (mode48 >= 2) {
            if (mode48 == 4) {
                if (entry->value48)
                    FUN_00969250(object, entry->value48, i);
                else
                    FUN_00969250(object, 0, i); /* the slot cleared */
            }
            if (mode48 == 3)
                FUN_00969250(object, entry->value40, i);
        }
    }
    return 1;
}
