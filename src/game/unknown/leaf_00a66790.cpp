/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_math.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16b2358 (config/vtables.derived.base.txt): it stores the vtable and releases
 * the block the pointer at +0x40 holds (tlg_game_block.h). The destructor is
 * the class's key function, so this file emits the vtable; the deleting one
 * is the compiler's. The other members are not traced. */
class Object00a66790 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; FUN_00a66ab0, not traced */
    virtual void slot1(); /* derived name; FUN_00a66f50 */
    virtual ~Object00a66790();

  private:
    u8 unknown8[0x8];
    /* +0x10: half the box's size on each axis (slot 1 places the centres
     * of its faces with them) */
    float extentX; /* derived name */
    float extentY; /* derived name */
    float extentZ; /* derived name */
    u8 unknown1c[0x24];
    void *unknown40;    /* +0x40: owned block */
    unsigned unknown48; /* +0x48: the count slot 1 turns points to */
    u8 unknown4c[0x14];
    Float4A rotation; /* +0x60: the box's rotation (slot 0 takes its conjugate) */
};

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived name: the point mirrored through the origin, its w kept */
static inline Float4A operator-(const Float4A &point)
{
    return Float4A(-point.x, -point.y, -point.z, point.w);
}

// NONMATCHING: 304 bytes for 336 single-unit, every instruction equal but two runs of four constant stores
// (+0x7c to +0x70 and +0x58 to +0x4c below the frame, each spanning two faces) that the build merges into
// one `vmovups` each; the base keeps eight `mov dword` (0xa66fc0, 0xa66fff). Copying named Float4A locals
// instead loads the extents as integers (`xor esi, 0x80000000`) (round 1136C, 3 compiles)
/* derived name: slot 1, FUN_00a66f50: the centres of the six faces, each
 * axis's negative side first, turned by the rotation in turn for the first
 * +0x48 of them; the turned point is not kept */
void Object00a66790::slot1()
{
    const float x = extentX;
    const float y = extentY;
    const float z = extentZ;
    const Float4A faces[6] = {-Float4A(x, 0.0f, 0.0f, 1.0f), Float4A(x, 0.0f, 0.0f, 1.0f),
                              -Float4A(0.0f, y, 0.0f, 1.0f), Float4A(0.0f, y, 0.0f, 1.0f),
                              -Float4A(0.0f, 0.0f, z, 1.0f), Float4A(0.0f, 0.0f, z, 1.0f)};
    Float4A turned;
    for (unsigned i = 0; i < unknown48; ++i)
        FUN_01343bb0(&turned, faces[i], rotation);
}

Object00a66790::~Object00a66790()
{
    FUN_00ebf3f0(unknown40);
}
