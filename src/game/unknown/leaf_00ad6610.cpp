/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7a50.h"

extern Type00503fb0 *D_57cada0; /* derived name: Object016a7a50's type */
extern Type00503fb0 *D_5939080; /* derived name: the target's type */

/* the two names Object016b3a20's slot 5 links its links under
 * (func_00ad6110.cpp): a target added, a target taken out */
extern Name D_582cf54; /* derived name */
extern Name D_582cf58; /* derived name */

/* derived name: the target added to the sensor (not traced) */
void FUN_00297590(Object016a7a50 *sensor, Object016b9108 *target);

/* derived names: what the links hand their handler: the kind of the
 * sender at +0x8 */
struct Sender00ad6610 /* derived name */
{
    u8 unknown0[0x8];
    int kind; /* +0x8 */
};

/* derived names: the message: its name at +0xc, the sensor's name at
 * +0x10, the target's at +0x14 */
struct Message00ad6610 /* derived name */
{
    u8 unknown0[0xc];
    Name name;   /* +0xc */
    Name sensor; /* +0x10 */
    Name target; /* +0x14 */
};

/* derived name: the sensor's character type for a sender's kind (the
 * base's table at 0x15cf610 for the kinds 2 to 5) */
static inline int charaTypeOf(int kind)
{
    switch (kind) {
    case 2:
        return 0;
    case 3:
        return 0;
    case 4:
        return 1;
    case 5:
        return 1;
    default:
        return 0;
    }
}

/* derived name: a link message handler (its pointer at 0x16b3a70): the
 * sensor and the target the message names, when both are found and the
 * sensor's character type is the sender kind's, get the target added
 * (D_582cf54) or the target's name taken out of the sensor's targets
 * (D_582cf58) */
// NONMATCHING: in a mini with func_00503fb0.cpp, 534 bytes for 543 (round 1220C, 2 compiles): everything the
// base's but its second null test of the target after the sensor's (`test r15, r15; je` at 0xad672b, the
// target's walk landing on the sensor's test); the build drops it, the target known found on that edge
void FUN_00ad6610(Sender00ad6610 *sender, Message00ad6610 *message) /* derived name */
{
    if (!message)
        return;
    const int kind = sender->kind;
    Object016a7a50 *sensor = findNamed<Object016a7a50>(message->sensor, D_57cada0);
    Object016b9108 *target = findNamed<Object016b9108>(message->target, D_5939080);
    if (!sensor || !target)
        return;
    if (charaTypeOf(kind) != sensor->charaType)
        return;
    if (message->name == D_582cf54) {
        FUN_00297590(sensor, target);
    } else if (message->name == D_582cf58) {
        for (unsigned i = 0; i < sensor->names580.size(); ++i) {
            if (sensor->names580.at(i) == target->name) {
                sensor->names580.removeAt(i);
                break;
            }
        }
    }
}
