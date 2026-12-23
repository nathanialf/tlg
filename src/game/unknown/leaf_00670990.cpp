/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac108.h"
#include "tlg_game_object016c7948.h"

extern Type00503fb0 *D_581b938; /* derived name: the graph's type, registered "Path" */

/* derived name: slot 11 of the vtable at 0x16ac108 (its pointer at
 * 0x16ac170): the graph (the registered "Path", the type at 0x581b938) is
 * looked up under the edge's parent, and the base's slot 10 runs with the
 * graph's "Disable" bit, or with 0 where there is no parent or no graph. The
 * call stands in both arms: the 0 has a block of its own that both null
 * tests reach (0x6709c0), and the two calls share one tail (0x6709c2). */
// NONMATCHING: 174 bytes for 64 in a mini with debug_draw.cpp: the link holds both calls of slot 10
// in line (cost 165 of 175), where the base calls it once behind both arms and sets its int (0x6709b5,
// 0x6709c0): the base's slot 10 reads the int and costs 175 or more with a 0 known. Its own bytes
// (0x822740 to 0x8227d3) hold no test of the int or of the "DebugGeometry" (+0x250), so they do not
// say what the draw that left them (the sine nothing reads, 0x8227ac) was given.
void Object016ac108::slot11()
{
    if (parent) {
        Object016c7948 *path = static_cast<Object016c7948 *>(FUN_00c57870(parent, D_581b938, 0));
        if (path) {
            Object016aeab0::slot10(path->flags & 1);
            return;
        }
    }
    Object016aeab0::slot10(0);
}
