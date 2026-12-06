/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object0042dbe0.h"
#include "tlg_game_object016b9108.h"

/* derived names: a link of the list at +0x280 of the object below */
struct Link003df5b0 {   /* derived name */
    Link003df5b0 *next; /* +0x0 */
};

/* derived names: the object FUN_003df5b0 labels: its name (+0xc), a pointer
 * at +0x38 that sends it to FUN_0051b500, a list at +0x280 and its position
 * at +0x2b0 */
struct Object003df5b0 : Object016b9108 { /* derived name */
    u8 unknown24[0x14];
    void *unknown38; /* +0x38 */
    u8 unknown40[0x240];
    Link003df5b0 *links; /* +0x280 */
    u8 unknown288[0x28];
    Position0042dbe0 position; /* +0x2b0 */
};

void FUN_0051b500(Object003df5b0 *object, u32 colour, u32 flags); /* derived name */

/* derived names: with a first argument and an object, a line of debug text
 * drawn 0.2 above the object's position in the colour given (flag 4), the
 * text given or else the object's name; then the object with a pointer at
 * +0x38 handed to FUN_0051b500 with the colour and 0x80000000, else its list
 * at +0x280 walked to its last link (whatever was done with it is not in
 * this build). The position and the style are temporaries of the call (no
 * lifetime marker between their stores, so z and w stay apart). Its callers
 * are not traced. */
void FUN_003df5b0(void *context, Object003df5b0 *object, u32 colour,
                  const char *text) /* derived name */
{
    if (!context || !object)
        return;
    const Position0042dbe0 &at = object->position;
    FUN_00205720(Position0042dbe0(at.x, at.y + 0.2f, at.z, at.w), TextStyle0042dbe0(colour, 1.0f),
                 4, "%s", text ? text : D_17ac870[object->name.index].string0);
    if (object->unknown38) {
        FUN_0051b500(object, colour, 0x80000000);
    } else if (Link003df5b0 *last = object->links) {
        while (last->next)
            last = last->next;
    }
}
