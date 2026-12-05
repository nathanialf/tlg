/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_vector.h"

/* derived names: FUN_002daca0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cbab0(D_15cb5dd, false);
Name D_57cbab4(D_15cb5e6, false);
Name D_57cbab8(D_15ca420, false);

/* derived names: a pool of parts (tlg_game_part0134af20.h), the object at
 * +0x238 of the records its four callers (0x29e940, 0x2a2db0, 0x2ca480,
 * 0x2cf000) fill: the parts given back are kept in the array at +0x310 */
class Pool002d8800 /* derived name */
{
  public:
    Part0134af20 *take(); /* FUN_002d8800 */

  private:
    u8 unknown0[0x310];
    Array05943280<Part0134af20 *> parts310; /* +0x310 */
};

/* FUN_002d8800: the first part kept taken out (the rest moved down), else a
 * new one made; then reset, its two rotations made (0, 0, 0, 1) and its
 * position set to this file's VECTOR_W */
Part0134af20 *Pool002d8800::take()
{
    Part0134af20 *part;
    if (parts310.size()) {
        part = parts310[0];
        parts310.removeAt(0);
    } else {
        part = new Part0134af20;
    }
    part->reset();
    part->rotation0 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    part->rotation10 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    part->position20 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    return part;
}
