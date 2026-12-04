/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

/* derived names: a record FUN_01360fd0, FUN_01364e80 and FUN_0136a700
 * reset (their bodies not traced): three points, a pointer, a fourth point,
 * two counted references, an index and two names */
struct Record01364c20 {    /* derived name */
    Value004af700 point0;  /* +0x0 */
    Value004af700 point10; /* +0x10 */
    Value004af700 point20; /* +0x20 */
    void *unknown30;       /* +0x30 */
    u8 unknown38[0x8];
    Value004af700 point40;                    /* +0x40 */
    AtomicRef0045c470<Object016b9108> held50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> held58; /* +0x58 */
    int index60;                              /* +0x60 */
    Name name64;                              /* +0x64 */
    Name name68;                              /* +0x68 */

    void reset(); /* derived name */
};

/* derived name: the record emptied, its points the w axis and its index -1 */
void Record01364c20::reset()
{
    point0.set(D_5814c80);
    point10.set(D_5814c80);
    point20.set(D_5814c80);
    unknown30 = 0;
    point40.set(D_5814c80);
    held50.clear();
    held58.clear();
    index60 = -1;
    name64.release();
    name68.release();
}
