/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsdevicecontext.h"

/* derived names: a target the renderer keeps in its table at +0x8e8, 16
 * bytes each (the rest not traced) */
struct Target00bb24d0 { /* derived name */
    JsUnknown *target;
    u8 unknown8[0x8];
};

/* derived names: the renderer (the object at 0x5835fb0, written out in
 * leaf_00e5ab20.cpp) as FUN_00bb24d0 reads it: its device context at
 * +0x2d8, a target at +0x838 and the table at +0x8e8 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x838 - 0x2e0];
    JsUnknown *target838; /* +0x838 */
    u8 unknown840[0x8e8 - 0x840];
    Target00bb24d0 targets8e8[1]; /* +0x8e8: the count not traced */
};

/* derived name: the context's draw of `count` vertices from `start`
 * (leaf_00e5ab20.cpp) */
void FUN_01312480(JsDeviceContext *self, u32 count, u32 start);

/* derived names: a draw of three vertices with the target at +0x838, the
 * table's target at the index and four pointers at +0x980 of the context,
 * which are cleared after it */
void FUN_00bb24d0(Object05835fb0 *renderer, u32 index, void *first, void *second, void *third,
                  void *fourth) /* derived name */
{
    renderer->context->setUnknown4698(renderer->target838);
    renderer->context->setUnknown4690(renderer->targets8e8[index].target);
    renderer->context->setUnknown980(first, second, third, fourth);
    FUN_01312480(renderer->context, 3, 0);
    renderer->context->clearUnknown980();
}
