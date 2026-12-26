/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0075f0b0.h"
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
    part->position20 = Float4A(VECTOR_W);
    return part;
}

/* derived names: the holder of the objects FUN_002d7a90 looks through: the
 * array at +0x350 */
struct Holder002d7a90 { /* derived name */
    u8 unknown0[0x350];
    Array05943280<Object016b9108 *> objects350; /* +0x350 */
};

struct Owner002d7cd0; /* derived name: not traced */

/* derived name: makes an object of the kind for the owner (not written) */
Ref00503fb0<PhysicsShapeSphere> FUN_002d7cd0(Owner002d7cd0 *owner);

/* the type the objects are looked for by (leaf_00a05e80.cpp) */
extern Type00503fb0 *D_5946d70;

/* derived name: the colour into +0x50 when a lane is off by the tolerance
 * or more, the change marked (the first half of the object's takeVectors) */
static inline void takeColour(PhysicsShape *object, const Float4A &colour)
{
    if (difference(object->rotation.x, colour.x) >= kTolerance ||
        difference(object->rotation.y, colour.y) >= kTolerance ||
        difference(object->rotation.z, colour.z) >= kTolerance ||
        difference(object->rotation.w, colour.w) >= kTolerance) {
        object->rotation = colour;
        object->flags |= 1;
    }
}

/* derived names: the holder's object of the kind at 0x5946d70 with the
 * value `key` at +0xc8, else one made for the owner; its vector at +0x40
 * cleared and its vector at +0x50 made this file's VECTOR_W when a lane is
 * off by the tolerance or more, each change marked */
// NONMATCHING: 108/141 in a mini with func_00503fb0.cpp (derivesFrom inlined as the link does), 573
// bytes as the base, the blocks the base's (round 1790F: the colour a lane-built Float4A by reference
// gives the base's two 8-byte loads into general registers, `mov rcx, [0x57cb9b0]; mov rsi,
// [0x57cb9b8]`). Left: the loop's registers (the base keeps the element in rax, the type in rcx, the
// wanted type in rdi, the counter in ebx: the found value joins in rax).
void FUN_002d7a90(Owner002d7cd0 *owner, Holder002d7a90 *holder, float key) /* derived name */
{
    PhysicsShapeSphere *object = 0;
    for (unsigned i = 0; i < holder->objects350.size(); ++i) {
        Object016b9108 *candidate = holder->objects350.at(i);
        if (isA(candidate, D_5946d70) &&
            static_cast<PhysicsShapeSphere *>(candidate)->radius == key) {
            object = static_cast<PhysicsShapeSphere *>(candidate);
            break;
        }
    }
    if (!object)
        object = FUN_002d7cd0(owner).get();
    if (fabsf(object->translation.x) >= kTolerance || fabsf(object->translation.y) >= kTolerance ||
        fabsf(object->translation.z) >= kTolerance) {
        object->translation = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        object->flags |= 1;
    }
    takeColour(object, Float4A(VECTOR_W));
}
