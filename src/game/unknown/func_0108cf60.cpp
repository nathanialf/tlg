/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016d4d28.h"
#include "tlg_game_object016c1280.h"
#include "tlg_game_restpose013fc8f0.h"
#include "tlg_libc.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"

/* derived names: FUN_0108cf60 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15c8d7d[21];

Name D_5ad10c0(D_15cb5dd, false);
Name D_5ad10c4(D_15cb5e6, false);

/* derived names: the two bones' turns about an axis for their lengths (a,
 * b) and the distance to reach (c) (func_00f509e0.cpp) */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* FUN_013fb310 */
template void Array05943280<FrameEntry0108cf60>::resize(unsigned);

/* FUN_013fa8d0 */
FrameSet0108cf60::FrameSet0108cf60()
{
    frames.resize(4);
}

/* FUN_013fae50: FUN_013e5560's body (func_00fda5c0.cpp) with this file's
 * VECTOR_W, slot 3 of the vtable at 0x16d57d0 calling it (leaf_01404cc0.cpp) */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch (tools/patches/llvm-3.7.1-unswitch-01-whole-invariant-branch.patch).
void FUN_013fae50(FramePoser013fccf0 *self, int count)
{
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(count);
}

/* derived name: for each of the five poses, the frame of the frame set and
 * the vector of the vector set at `frame` take the model's pose: its
 * position and its rotation turned to w not negative, then its vector at
 * +0x20; slot 4 of the vtable at 0x16d5670 */
// NONMATCHING: register assignment and order only (59/97, every instruction the base's
// operation): the base keeps the counter in rax and the sets' block in rsi where this has
// rcx and rax, and stores the stack guard before the frame's offsets; an int or unsigned
// counter and the index read before the frame change nothing. Round 1681E (no source compile; 13
// orders of the link-stage IR through the code generator alone): the six first loads of the loop
// in eleven orders (the base's final order among them) and the frame's widening first or last in
// the entry block leave the entry as it is: the loop's load order is not the cause. The entry
// block is: the base widens the frame AFTER the guard's store, in rax, scales it there, stores
// it to its slot and then clears rax for the counter (0x1404689..0x140469d); the build has the
// widening in rdx ahead of the guard's store and the counter in rcx, and every register of the
// loop follows from those two.
void FUN_01404660(VectorPoser01404660 *self, int frame) /* derived name */
{
    for (int i = 0; i < 5; ++i) {
        takePose(self->sets.at(i).frames.at(frame), self->model, self->indices.at(i));
        self->vectorSets.at(i).vectors.at(frame) =
            self->model->skeleton.poses[self->indices.at(i)].unknown20;
    }
}

/* derived names: slot 6 of the vtable at 0x16d5668 (Object016d6130::FUN_01448aa0's shape,
 * func_01174d00.cpp): the frame `frame` of each of the five poses' frame sets made the one
 * between its frames `from` and `to` at the fraction, and the vector `frame` of its vector set
 * the same mix of the two */
// NONMATCHING: 104/167 at 805 bytes for 801 (round 1693E; 95/167 since the compiler of round 1691E,
// remat-01; 26/169 before it). Round 1693E (4 compiles, 2 of them diagnostics): (1) the remainder taken
// before the two splats gives the base's vector half of the entry (1.0 loaded first, the fraction kept in
// xmm0 and saved in xmm2 across the second splat): kept. (2) DIAGNOSTIC, not in the tree (it casts over the
// frame's fields; e1693/func_0108cf60.cpp.diag_float4a): the frame copied as two 16-byte aligned structs
// through a reference bound before the call = 126/167 at 810 bytes: `frame` << 5 in r12 at the entry, the
// block in r14, every line from the second call on the base's but six spill slots. HELD on the frame's
// model: Frame016c1128 as two Float4A (tlg_game_frame.h, 41 units; the 664 family's question). Left after
// it (9 bytes): the base keeps `from` in rbx and `to` in r15 over the first call (five callee-saved
// registers in the first pass), this build `from` in r15 and `to` spilled (rbx idle until the second
// pass). 805 bytes for 801, single-unit (round 1546S, 1 compile): FUN_01448aa0's residual: the
// base sign-extends the three indices and shifts `frame` by 5 at the entry (`movsxd r12, esi;
// mov [rbp-0x78], r12; shl r12, 5`), keeping it in r12 and the first frames block in r14 across the
// first call; this build shifts `frame` after the call (r14) with the block in r12.
// Round 1681E (one diagnostic of the link-stage IR through the code generator, no source
// compile): with the target frame's address made BEFORE the first call and its first vector
// stored through a cast of that address (not through a member address remade at the store) the
// differing lines fall from 162 to 77 and the shift stands at the entry as the base's. This
// build's IR remakes both member addresses after the call (InstCombine merges the element's
// address into them). A 16-byte copy of a struct-typed first member (a Float4A: a memcpy whose
// destination is a cast of the element's address) keeps the early address; a Vec4 load and store
// through member 0 does not: evidence for the frame as two Float4A (the 664 family's model
// question). The stack address of the result kept in r15 (left then) is the base's since remat-01.
// Round 1772F: FUN_00f861d0 takes the frame as a parameter (its own bytes: nothing handed back at
// 0xf8659f), so the frame between is a local here, and Frame016c1128's constructor (zero, VECTOR_W) now
// runs in the loop: 355 bytes for 801, 8 of 167 single-unit (was 805, 104 of 167 with the result by value); the loop is not unrolled. The base does not construct it (no store to
// the frame before the call, FUN_01431a70 at 0x1431aa2 to 0x1431ada): the type's default constructor
// writes nothing at these sites = the model question of tlg_game_frame.h, not this unit's.
void FUN_014047f0(VectorPoser01404660 *self, int frame, int from, int to,
                  float fraction) /* derived name */
{
    const float rest = 1.0f - fraction;
    const Vec4 toWeight = _mm_set1_ps(fraction);
    const Vec4 fromWeight = _mm_set1_ps(rest);
    for (int i = 0; i < 5; ++i) {
        Array01343a80<Frame016c1128> &frames = self->sets.at(i).frames;
        Frame016c1128 between;
        FUN_00f861d0(between, frames.at(from), frames.at(to), fraction);
        setFrame(frames.at(frame), between);
        Array01343a80<Vector4> &vectors = self->vectorSets.at(i).vectors;
        vectors.at(frame).v = fromWeight * vectors.at(from).v + toWeight * vectors.at(to).v;
    }
}

/* derived name: every frame of the five poses' frame sets back to the
 * pose's frame at rest and every vector of their vector sets to one, for
 * the first five frames (called twice by FUN_01080440) */
// NONMATCHING: draft, 3 compiles. This form gives the base's frame (the guard, the frame at rbp-0x30
// built zero and VECTOR_W before the loop, read again for every copy); left: each 32-byte copy is one
// `vmovups ymm` pair here where the base copies two aligned halves (`vmovaps xmm`, the rotation's half
// through `lea r9, [rbp-0x20]`, the rest pose's +0x20 read first). Member-wise Float4A copies
// (compile 3) split the copies but promote one half out of the frame. Lead: a frame type whose copy is
// two 16-byte memcpys with neither half typed.
void FUN_013fc8f0(VectorPoser01404660 *self) /* derived name */
{
    RestFrame013fc8f0 frame;
    for (int i = 0; i < 5; ++i) {
        frame = self->model->skeleton.data->restPoses[self->indices.at(i)].frame;
        for (int k = 0; k < 5; ++k) {
            reinterpret_cast<RestFrame013fc8f0 &>(self->sets.at(i).frames.at(k)) = frame;
            self->vectorSets.at(i).vectors.at(k) = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
}

/* derived name: slot 3 of the vtable at 0x16d5668 (FUN_01404660 is its slot 4): the model kept at +0x8
 * and the int at +0x9c, every frame set made `frames` frames long (FUN_013fae50),
 * then each of the five vector sets made `frames` vectors long, zero, and
 * every vector set to one (the base splits the five sets' loop on count
 * being 0, docs/DECISIONS.md D92) */
void Object016d5668::slot3(FadeModel013d4610 *model, int value, unsigned frames)
{
    this->model = model;
    unknown9c = value;
    FUN_013fae50(reinterpret_cast<FramePoser013fccf0 *>(this), frames);
    for (int i = 0; i < 5; ++i) {
        vectorSets.at(i).vectors.resize(frames);
        for (unsigned k = 0; k < frames; ++k)
            vectorSets.at(i).vectors.at(k) = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
    }
}

/* derived name: slot 0 of Object016d56e8, its key function: the base holds
 * one body for it and 64 other slots (FUN_013e7660, leaf_013e7660.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Part016d56e8
 * (tlg_game_object016d4d28.h) */
void Object016d56e8::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
}

/* FUN_01400e60: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d56e8::Object016d56e8(unsigned count) : model(0), count(count)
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

/* FUN_013fb410: the vector sets' array made five long through its resize
 * (FUN_0108d540, called by the four classes of this shape), the zero
 * vectors' in line */
Object016d5668::Object016d5668() : Object016d56e8(5), unknown9c(0), unknownd0(_mm_set1_ps(1.0f))
{
    vectorSets.resize(5);
    vectorsb8.resize(5);
}

/* FUN_013fac20: five keys; the frame at +0x60 made anew, the five values
 * cleared, two records, then slot 6. Called by the holder's constructor
 * FUN_01078df0 below, with the records' resize FUN_013fb000 (round 899S:
 * with this the resize's only caller, the link inlines the resize) */
Object016d5710::Object016d5710()
    : Object016d56e8(5), unknown9c(0), unknownc0(0), unknownc4(0), unknown108(0)
{
    reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
    valuesf0.resize(5);
    for (int i = 0; i < 5; ++i)
        valuesf0[i] = 0;
    unknowne8 = 1;
    unknowne0 = 2;
    recordsc8.resize(2);
    unknown110[0] = 0.98f;
    unknown110[1] = 0.992f;
    unknown110[2] = 0.25f;
    unknown110[3] = 0.35f;
    slot6();
}

/* FUN_013fb0e0: the same over the other class, two frame entries, then
 * slot 10 */
Object016d5760::Object016d5760()
    : Object016d56e8(5), unknownc0(0), unknownc4(0), unknown108(0.0f), unknown10c(0), unknown110(0)
{
    reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
    valuesf0.resize(5);
    for (int i = 0; i < 5; ++i)
        valuesf0[i] = 0;
    unknowne8 = 1;
    unknowne0 = 2;
    entries.resize(2);
    unknown114 = 0.25f;
    unknown118 = 0.35f;
    slot10();
}

/* slot 6: the current entry's second frame turned from the direction to
 * its third frame toward the direction to the target's position, then its
 * third frame the target and its fourth the next (FUN_014622f0's body,
 * func_011af640.cpp) */
void Object016d5760::FUN_01403470(const Frame016c1128 &target, const Frame016c1128 &next)
{
    const FrameEntry0108cf60 &entry = entries.at(unknowne8);
    const Float4A &second = entry.frames[1].unknown0; /* derived name */
    const Float4 origin(second.x, second.y, second.z, second.w);
    Float4 from = direction(origin, entry.frames[2].unknown0);
    Float4 to = direction(origin, target.unknown0);
    Float4A turn;
    FUN_01401f60(&turn, &from, to);
    FUN_013cf1d0(&entries.at(unknowne8).frames[1].unknown10.xyzw, turn);
    setFrame(entries.at(unknowne8).frames[2], target);
    setFrame(entries.at(unknowne8).frames[3], next);
}

/* the current entry's frames given to the keys: the length between its
 * second and third positions kept in the entry, the second and third keys'
 * rotations solved by FUN_00f53f00 for the lengths between the keys, the
 * second turned by the entry's second rotation and the third by the second,
 * the first, fourth and fifth rotations the entry's, then each key's position
 * the one before it moved along that key's x axis by the length between them
 * (its w kept). Every access re-reads the entry: the stores and calls
 * between may write the arrays (the index and the entries' address loaded
 * again each time, 0x14007aa, 0x140080d, 0x1400832) */
// NONMATCHING: 168/176, 832 bytes as the base (round 2032S, 6 compiles): only the loads that feed
// FUN_00f53f00 differ in order (base 0x14007aa: the index and the entries' address, then values80,
// then the reach; here values80 first). The base's IR has the entry's address made before the
// lengths are read and the VECTOR_Z temporary built after the reach, in this function's frame (its
// own slot below the axes', 0x14007e1); an inline helper taking the entry gives the order but its
// temporary takes the inliner's lifetime markers and shares the axes' slot (frame 0x18), and the
// temporary passed in from here is stored before the lengths are read. Lead: the form that binds the
// entry before the call's arguments with the temporary made here (cf. FUN_013e63b0, whose reach is
// a local).
void Object016d5760::FUN_01400700()
{
    const Float4A &second = entries.at(unknowne8).frames[1].unknown0; /* derived name */
    const Float4A &third = entries.at(unknowne8).frames[2].unknown0;  /* derived name */
    entries.at(unknowne8).unknown80 =
        sqrtf(lengthSquared(third.x - second.x, third.y - second.y, third.z - second.z));
    FUN_00f53f00(values80[2], values80[3], entries.at(unknowne8).unknown80, Float4(VECTOR_Z),
                 frames40.at(1).unknown10.xyzw, frames40.at(2).unknown10.xyzw);
    frames40.at(0).unknown10 = entries.at(unknowne8).frames[0].unknown10;
    FUN_013cf1d0(&frames40.at(1).unknown10.xyzw, entries.at(unknowne8).frames[1].unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(2).unknown10.xyzw, frames40.at(1).unknown10.xyzw);
    frames40.at(3).unknown10 = entries.at(unknowne8).frames[2].unknown10;
    frames40.at(4).unknown10 = entries.at(unknowne8).frames[3].unknown10;
    frames40.at(0).unknown0 = entries.at(unknowne8).frames[0].unknown0;
    layKey(1);
    layKey(2);
    layKey(3);
    layKey(4);
}

/* derived names: FUN_01078df0, the holder's constructor (made by
 * FUN_01078c90 in a 0x1600-byte block): the two bases, the fields after the
 * part cleared and four factors, the tracks and the frame sets built in
 * member order, then the flags, the Name from a string and the pointers
 * after it (FUN_01047db0's form) */
// NONMATCHING: 4885 bytes for 5061 in a probe module (with leaf_00c1b7f0.cpp,
// leaf_013fb000.cpp, leaf_0139e0d0.cpp), every call and member the base's
// (round 959C). Residual: (a) the nine resizes inlined from the tracks'
// constructors keep the null arm of the owner lookup in the base (`movzx
// ecx, byte [rsi-0x10]; xor edi, edi; cmp ecx, 0xa; jne`) and fold it here,
// the open class of reallocateOwnedBlock (tlg_game_block.h); (b) the 90 and
// 180 angles of the Track016d5710 / Track016d5760 members (the base's ymm at
// +0x134 and two dwords, then xmm/xmm/dword/dword, then ten dwords; here the
// SLP vectoriser's VF 4); (c) Part016d56e8's last three floats, three dwords
// in the base, a qword and a dword here; then the registers. The merged
// vtables of the Track classes have no row in config/vtables.derived.base.txt.
Object016c1280::Object016c1280(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(0), unknown1c4(0), unknown1c8(0),
      unknown1cc(8.0f), unknown1d0(24.0f), unknown1d4(0.25f), unknown1d8(0.35f)
{
    unknown1e0 = false;
    unknown1e4 = -1;
    unknown1e8 = -1;
    active1ec = 0;
    unknown1f0 = 0;
    name1dc = Name(D_15c8d7d, false);
    registry = 0;
    unknown210 = 0;
    unknown218 = 0;
}

/* derived name: FUN_011b0780 (func_011af640.cpp) with this file's VECTOR_W */
void FUN_0108d120(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
                  float z, float axisX, float axisY, float axisZ) /* derived name */
{
    const Float4A to = relativeTo(*target, x, y, z);
    Float4A up = relativeTo(*vector, x, y, z);
    const float dot = to.x * up.x + to.y * up.y + to.z * up.z;
    const float lengths =
        sqrtf(lengthSquared(to.x, to.y, to.z)) * sqrtf(lengthSquared(up.x, up.y, up.z));
    float angle = 0.0f;
    if (lengths >= 1e-10f) {
        const float cosine = dot / lengths;
        angle = acosf(cosine < -1.0f ? -1.0f : cosine > 1.0f ? 1.0f : cosine) * 57.295776f;
    }
    if (angle < 5.0f) {
        const float toUp = ((angle > 2.0f ? angle : 2.0f) - 2.0f) / 3.0f;
        const float toAxis = 1.0f - toUp;
        const Vector0077bac0 turned =
            toUp * Vector0077bac0(up) + toAxis * Vector0077bac0(axisX, axisY, axisZ);
        up.set(turned.x, turned.y, turned.z, vector->w);
        makeUnit(up);
    }
    _mm_store_ps(out->v, VECTOR_W.v);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, to.x, to.y, to.z, 1)) {
        matrix.getRotation(*out);
    } else {
        const Float4A w(VECTOR_W);
        out->set(w.x, w.y, w.z, w.w);
    }
}

/* slot 5: the frame between `from` and `to` about the pivot: each position's
 * offset from the pivot made a direction when it is long enough, the length
 * blended by the first factor, `to`'s direction turned toward `from`'s by
 * the turn FUN_01401f60 finds scaled by the same weight; the rotation the
 * slerp at the second factor. The result is built by assignment from
 * zero and the unit's VECTOR_W: the rotation's 16-byte copy keeps its
 * address (`lea rbx, [r14 + 0x10]`, 0x1401d38) for the last store
 * (0x1401f33 `[rbx]`) */
Frame016c1128 Object016d5710::slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                    const Float4A &pivot)
{
    const Frame016c1128 a(from);
    const Frame016c1128 b(to);
    const float s = 1.0f - t;
    const float weight = s * unknown110[2];
    const float rest = 1.0f - weight; /* derived name */
    const float turnWeight = s * unknown110[3];
    Frame016c1128 result(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                         reinterpret_cast<const Float4A &>(VECTOR_W));
    Float4 toward(relativeTo(b.unknown0, pivot.x, pivot.y, pivot.z));
    const float toLength = sqrtf(toward.x * toward.x + toward.y * toward.y + toward.z * toward.z);
    if (toLength > 1e-10f) {
        const float scale = 1.0f / toLength;
        const float x = scale * toward.x, y = scale * toward.y, z = scale * toward.z;
        toward.x = x;
        toward.y = y;
        toward.z = z;
    }
    Float4 away(a.unknown0.x - pivot.x, a.unknown0.y - pivot.y, a.unknown0.z - pivot.z,
                a.unknown0.w);
    const float fromLength = sqrtf(away.x * away.x + away.y * away.y + away.z * away.z);
    if (fromLength > 1e-10f) {
        const float scale = 1.0f / fromLength;
        const float x = scale * away.x, y = scale * away.y, z = scale * away.z;
        away.x = x;
        away.y = y;
        away.z = z;
    }
    const float length = fromLength * weight + toLength * rest;
    Float4A turn;
    FUN_01401f60(&turn, &toward, away);
    Float4A scaled;
    FUN_013f33a0(&scaled, &turn, weight);
    turn = scaled;
    result.unknown0 =
        turned(turn, Float4(toward.x * length, toward.y * length, toward.z * length, toward.w));
    const float x = result.unknown0.x + pivot.x, y = result.unknown0.y + pivot.y,
                z = result.unknown0.z + pivot.z;
    result.unknown0.x = x;
    result.unknown0.y = y;
    result.unknown0.z = z;
    result.unknown10.xyzw = slerp(a.unknown10.xyzw, b.unknown10.xyzw, 1.0f - turnWeight);
    return result;
}

/* slot 9, FUN_01403660: FUN_01401a00's body (func_0108cf60.cpp) with this file's VECTOR_W */
Frame016c1128 Object016d5760::slot9(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                    const Float4A &pivot)
{
    const Frame016c1128 a(from);
    const Frame016c1128 b(to);
    const float s = 1.0f - t;
    const float weight = s * unknown114;
    const float rest = 1.0f - weight; /* derived name */
    const float turnWeight = s * unknown118;
    Frame016c1128 result(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                         reinterpret_cast<const Float4A &>(VECTOR_W));
    Float4 toward(relativeTo(b.unknown0, pivot.x, pivot.y, pivot.z));
    const float toLength = sqrtf(toward.x * toward.x + toward.y * toward.y + toward.z * toward.z);
    if (toLength > 1e-10f) {
        const float scale = 1.0f / toLength;
        const float x = scale * toward.x, y = scale * toward.y, z = scale * toward.z;
        toward.x = x;
        toward.y = y;
        toward.z = z;
    }
    Float4 away(a.unknown0.x - pivot.x, a.unknown0.y - pivot.y, a.unknown0.z - pivot.z,
                a.unknown0.w);
    const float fromLength = sqrtf(away.x * away.x + away.y * away.y + away.z * away.z);
    if (fromLength > 1e-10f) {
        const float scale = 1.0f / fromLength;
        const float x = scale * away.x, y = scale * away.y, z = scale * away.z;
        away.x = x;
        away.y = y;
        away.z = z;
    }
    const float length = fromLength * weight + toLength * rest;
    Float4A turn;
    FUN_01401f60(&turn, &toward, away);
    Float4A scaled;
    FUN_013f33a0(&scaled, &turn, weight);
    turn = scaled;
    result.unknown0 =
        turned(turn, Float4(toward.x * length, toward.y * length, toward.z * length, toward.w));
    const float x = result.unknown0.x + pivot.x, y = result.unknown0.y + pivot.y,
                z = result.unknown0.z + pivot.z;
    result.unknown0.x = x;
    result.unknown0.y = y;
    result.unknown0.z = z;
    result.unknown10.xyzw = slerp(a.unknown10.xyzw, b.unknown10.xyzw, 1.0f - turnWeight);
    return result;
}
