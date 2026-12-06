/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_component002a45c0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: an object of the type D_58143c8 points to (or of one
 * derived from it): two words at +0x28 and +0x2c, set together */
class Object0048f7e0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    int unknown28; /* +0x28 */
    int unknown2c; /* +0x2c */
};

/* derived names: the component FUN_002a45c0 finds as this function reads
 * it: its objects at +0x68, inside Component00503fb0's untraced bytes */
struct Objects0048f7e0 { /* derived name */
    u8 unknown0[0x68];
    Array05943280<Object016b9108 *> objects; /* +0x68 */
};

extern const char D_1594000[11]; /* derived name: the record's key */
extern Type00503fb0 *D_58143c8;  /* derived name: the objects' type */

/* derived names: the node's record under the key the string at 0x1594000
 * names (the name made, copied into the table, for the lookup and let go
 * after it, 0x48f864): each of
 * its objects of the type D_58143c8 points to gets 1 at +0x28 and 12124187
 * at +0x2c (one 8-byte store, 0x48f8c5) */
// NONMATCHING: mini (with func_00503fb0.cpp) 318 bytes against 271: the base keeps the key's index
// in a register across FUN_002a45c0 (`mov r14d, eax`, no reload of [rbp-0x30]) and reads the type
// at 0x58143c8 once before the loop: both what the module's attribute inference gives when the
// callee's body is there (as FUN_00cbc5a0's for leaf_0043bdc0.cpp's name). Waits on FUN_002a45c0
// (639 bytes, not written).
void FUN_0048f7e0(Object016b85e0 *node) /* derived name */
{
    Name key(D_1594000, false);
    Objects0048f7e0 *record = reinterpret_cast<Objects0048f7e0 *>(FUN_002a45c0(node, &key, 0));
    key.release();
    if (!record)
        return;
    for (unsigned i = 0; i < record->objects.size(); ++i) {
        if (Object0048f7e0 *object =
                static_cast<Object0048f7e0 *>(kindOf(record->objects.at(i), D_58143c8))) {
            object->unknown28 = 1;
            object->unknown2c = 12124187;
        }
    }
}
