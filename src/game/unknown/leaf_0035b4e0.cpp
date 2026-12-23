/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debug_draw.h"
#include "tlg_game_debugtext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016a8910.h"
#include "tlg_libc.h"

/* derived names: the holder the pointer at 0x57c9390 holds at +0x68, as
 * FUN_003447b0 reads it: the object at +0xc8 with a name at +0xc0, an angle
 * at +0xd0 */
struct Record0035b4e0 { /* derived name */
    u8 unknown0[0x16];
    u16 flags16; /* +0x16 */
};

struct Named0035b4e0 { /* derived name */
    u8 unknown0[0xc0];
    Name name; /* +0xc0 */
};

struct Holder0035b4e0 { /* derived name */
    u8 unknown0[0xc8];
    Named0035b4e0 *unknownc8; /* +0xc8 */
    float unknownd0;          /* +0xd0 */
};

struct Object057c9390 { /* derived name: the object, seen from here */
    u8 unknown0[0x68];
    Holder0035b4e0 *unknown68; /* +0x68 */
};

extern Object057c9390 *D_57c9390;

/* derived name: slot 13 of the vtable at 0x16a8910: the pool's level reset,
 * then, where this thread may use the holder's named record, the object's
 * debug draws (empty in the retail build): the holder's angle when bit 0 of
 * +0x238 is set, "ESC" at the position (+0x120), the z axis turned by the
 * rotation (+0x140), and, when the float at +0x24c is positive, a quarter
 * turn each way and a mark per unit up to half of it; +0x238 cleared */
void Object016a8910::FUN_0035b4e0()
{
    if (Pool00822250 *pool = pool240.get())
        pool->resetLayer();
    Holder0035b4e0 *holder = D_57c9390->unknown68;
    Named0035b4e0 *named = holder->unknownc8;
    if (named && named->name.index != 0) {
        const Record0035b4e0 *record =
            static_cast<const Record0035b4e0 *>(D_17ac870[named->name.index].record18);
        if (record && ((record->flags16 & 4) || threadMayUse())) {
            if (unknown238 & 1) {
                /* a call in each arm (cookbook 1153: the zero on its own block, the
                 * two calls joined by the tail merge, 0x35b5ab) */
                float sine = holder ? sin(holder->unknownd0 * 2.3f) : sin(0.0f);
                debugDrawValue(sine);
            }
            /* the position's own address passed (0x35b5c4: `lea rdi, [r15+0x120]`), read
             * as the point FUN_00205720 takes, as leaf_00757f20.cpp reads it */
            FUN_00205720(reinterpret_cast<const Float4 &>(unknown120),
                         TextStyle00205810(0xcc000099, 1.0f), 4, "ESC");
            /* the result's slot above the argument's (0x35b5f5: `lea rdi, [rbp-0x40]`) */
            Float4A forward = FUN_01343bb0(Float4A(0.0f, 0.0f, 1.0f, 0.0f), unknown140.xyzw);
            debugDrawValue(forward.x);
            if (unknown24c > 0.0f) {
                float upX = cos(1.57079637f);
                debugDrawValue(upX);
                float upY = sin(1.57079637f);
                debugDrawValue(upY);
                float downX = cos(-1.57079637f);
                debugDrawValue(downX);
                float downY = sin(-1.57079637f);
                debugDrawValue(downY);
                float end = unknown24c * 0.5f;
                for (float mark = 1.0f; mark < end; mark += 1.0f)
                    debugDrawValue(mark);
            }
            unknown238 = 0;
        }
    }
}
