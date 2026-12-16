/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016d4d28.h"

/* derived names: FUN_01174d00 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad4c60(D_15cb5dd, false);
Name D_5ad4c64(D_15cb5e6, false);

/* FUN_01446a80: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d6178::Object016d6178(unsigned count) : model(0), count(count)
{
    values10.resize(count);
    sets28.resize(count);
    frames40.resize(count);
    values80.resize(count);
    for (u8 key = 0; key < count; ++key) {
        values10[key] = 0;
        values80[key] = 0;
        frames40[key].unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        frames40[key].resetSecond();
    }
}

/* FUN_01446550: the vtable of Object01446550 merges with Object016d6130's,
 * emitted here through its key function FUN_01448740, so the one address is
 * formed once. The four sets are written one by one: as a loop of four 3.7.1
 * keeps the loop (815 bytes), the base has four copies. Equal in a module
 * with leaf_0139e0d0.cpp (the thread's heap index), func_0108cf60.cpp and
 * leaf_013e71b0.cpp (the two resizes it calls). */
Object01446550::Object01446550()
{
    sets170.resize(4);
    unknown160[0] = -1;
    sets170.at(0).frames.resize(3);
    unknown160[1] = -1;
    sets170.at(1).frames.resize(3);
    unknown160[2] = -1;
    sets170.at(2).frames.resize(3);
    unknown160[3] = -1;
    sets170.at(3).frames.resize(3);
}

/* derived name: slot 3 of the vtable at 0x16d6130 (FUN_01404480's shape,
 * func_0108cf60.cpp), the class's key function: the model kept at +0x8 and
 * the int at +0x9c, every frame set made `count` frames long with this file's
 * VECTOR_W (the body of FUN_013e5560 in line here), then each of the five
 * vector sets made `count` vectors long, zero, and every vector set to one */
void Object016d6130::FUN_01448740(FadeModel013d4610 *model, int value, unsigned count)
{
    this->model = model;
    unknown9c = value;
    for (unsigned i = 0; i < this->count; ++i)
        sets28.at(i).frames.resize(count);
    for (int i = 0; i < 5; ++i) {
        vectorSets.at(i).vectors.resize(count);
        for (unsigned k = 0; k < count; ++k)
            vectorSets.at(i).vectors.at(k) = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
    }
}

/* derived name: slot 4 of the vtable at 0x16d6130 (FUN_01404660's shape,
 * func_0108cf60.cpp): for each of the five poses, the frame of the frame set
 * and the vector of the vector set at `frame` take the model's pose: its
 * position and its rotation turned to w not negative, then its vector at
 * +0x20 */
// NONMATCHING: 59/97, 393 bytes as the base: FUN_01404660's residual (func_0108cf60.cpp), register
// assignment and order only: the base keeps the counter in rax and the sets' block in rsi where this
// has rcx and rax, and stores the stack guard before the frame's offsets. The index read through
// pose(int) for the vector (a u32 index zero-extended it: 55/97)
void Object016d6130::FUN_01447300(int frame)
{
    for (int i = 0; i < 5; ++i) {
        takePose(sets28.at(i).frames.at(frame), model, values10.at(i));
        vectorSets.at(i).vectors.at(frame) = model->pose(values10.at(i)).unknown20;
    }
}

/* slot 6: the frame `frame` of each of the five poses' frame sets made the
 * one between its frames `from` and `to` at the fraction, and the vector
 * `frame` of its vector set the same mix of the two */
// NONMATCHING: 104/167 at 805 bytes for 801 (round 1693E, 1 compile; 95/167 before): the five unrolled
// calls, the frame copies, the weights' splats (the fraction's first) and each mix's add (the fraction's
// product first) are the base's, and the entry's vector half since the remainder is taken before the
// splats (the base loads 1.0 before it splats the fraction, 0x1448ac6). Left: FUN_014047f0's residual
// (func_0108cf60.cpp's note: the frame's model, then `from` and `to` in rbx and r15).
// Round 1772F: FUN_00f861d0 takes the frame as a parameter (its own bytes: nothing handed back at
// 0xf8659f), so the frame between is a local here, and Frame016c1128's constructor (zero, VECTOR_W) now
// runs in the loop: 355 bytes for 801, 8 of 167 single-unit (was 805, 104 of 167 with the result by value); the loop is not unrolled. The base does not construct it (no store to
// the frame before the call, FUN_01431a70 at 0x1431aa2 to 0x1431ada): the type's default constructor
// writes nothing at these sites = the model question of tlg_game_frame.h, not this unit's.
void Object016d6130::FUN_01448aa0(int frame, int from, int to, float fraction)
{
    const float rest = 1.0f - fraction;
    const Vec4 toWeight = _mm_set1_ps(fraction);
    const Vec4 fromWeight = _mm_set1_ps(rest);
    for (int i = 0; i < 5; ++i) {
        Array01343a80<Frame016c1128> &frames = sets28.at(i).frames;
        Frame016c1128 between;
        FUN_00f861d0(between, frames.at(from), frames.at(to), fraction);
        setFrame(frames.at(frame), between);
        Array01343a80<Vector4> &vectors = vectorSets.at(i).vectors;
        vectors.at(frame).v = fromWeight * vectors.at(from).v + toWeight * vectors.at(to).v;
    }
}
