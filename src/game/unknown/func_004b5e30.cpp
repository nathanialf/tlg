/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aa220.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004b5e30 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
/* derived name: zero, defined with tlg_math.h's constants (float4_points.cpp) */
extern const float FLOAT_ZERO;

Name D_57d8250(D_15cb5dd, false);
Name D_57d8254(D_15cb5e6, false);

/* derived names: the constructor of Object016aa220 (FUN_004b4ea0, called by
 * its creator FUN_004b4d40): the reference and the flags cleared in one
 * 16-byte store, the int at +0x64 cleared, +0x84 set to FLOAT_ZERO; then the body empties the
 * reference by compare-and-swap and sets the fields in the base's order,
 * the vector at +0x40 set lane by lane from this file's VECTOR_Z (two
 * 64-bit loads of 0x57d8120, four 32-bit stores). */
Object016aa220::Object016aa220(const Name &name)
    : Object016b9108(name), recognitionFlags(0), aiRecognitionFlags(0), unknown64(0),
      unknown84(FLOAT_ZERO)
{
    SoldierTarget.clear();
    unknown70 = 0;
    unknown78 = 0;
    unknown74 = -HUGE_VALF;
    unknown60 = -HUGE_VALF;
    unknown68 = 0;
    unknown6c = 0;
    precedingCount = 0;
    unknown80 = 0;
    unknown88 = 0;
    unknown8c = 0;
    unknown30 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    setLanes(unknown40, VECTOR_Z);
}
