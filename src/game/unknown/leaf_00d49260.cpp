/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_rotation.h"

/* derived names: an entry of the table below: a hash, a name and a value
 * with nothing to release (not traced) */
struct Entry016ba630 {
    u32 hash;  /* +0x0 */
    Name name; /* +0x4 */
    s16 value; /* +0x8: the bone's index in the array (FUN_00d49500) */
    u8 unknownA[0x6];
    Entry016ba630 *next; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16ba630
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d49070
 * and its destructor FUN_00d49260), derived from Object016b85e0 (its
 * destructor 0xc55550): the base's slots and fields are not traced, so the
 * bytes below the first member here are the base's or this class's. Its
 * own fields are traced where the destructor tears them down: an array of
 * counted references at +0x238, a heap block at +0x250, a table of 64
 * buckets of named entries at +0x260 and a counted reference at +0x480. */
class Object016ba630 : public Object016b85e0 /* derived name */
{
  public:
    virtual ~Object016ba630();
    void rebuild();     /* derived name */
    void updateWorld(); /* derived name */

  private:
    Array05943280<Ref00503fb0<Object016b9108>> array238; /* +0x238 */
    Transforms00beee10 *transforms;                      /* +0x250: derived name (FUN_00d49500) */
    float charaScale;                                    /* +0x258: the registration's */
    u8 unknown25c[0x4];
    NameTable<Entry016ba630, 64> table260; /* +0x260 */
    Ref00503fb0<Object016b9108> held480;   /* +0x480 */
};

/* derived name: the complete destructor: the array's references are
 * released with its block kept and the heap block given back, then the
 * members are torn down, last first, and the base's destructor
 * FUN_00c55550 runs as a tail call. FUN_00d494e0, slot 1, is the deleting
 * one. The destructor is the class's key function, so this file emits the
 * vtable. */
Object016ba630::~Object016ba630()
{
    array238.removeAll();
    FUN_00ebf3f0(transforms);
}

/* derived name: the type a node's parent must be of to count as a bone
 * (leaf_00d49bb0.cpp, leaf_00c139d0.cpp) */
extern const Type00503fb0 *D_5948eb8;

/* derived name: the matrix of a rotation, three scales and a position
 * (leaf_00206960.cpp) */
void FUN_00206960(Matrix01343890 *out, const Float4A &q, float scaleX, float scaleY, float scaleZ,
                  const Float4A &position); /* derived name */

/* derived names: a node of the list at +0x238, the registered "Bone" (the
 * type at 0x5948eb8, D_5948eb8: 0x280 bytes, parent "Entity"; the field
 * names are the registration's): a scene node whose local scale is the four
 * floats at +0x100 (between the position and the rotation) and which keeps
 * its root rotation, position and scale after the scene node's fields */
class Bone00d49880 : public Object016b85e0 /* derived name */
{
  public:
    /* +0x100 */
    const Float4A &scale() const /* derived name */
    {
        return Object016b85e0::scale;
    }

    Float4A rootRotation;     /* +0x240 */
    Float4A rootPosition;     /* +0x250 */
    Float4A rootScale;        /* +0x260 */
    Object016ba630 *skeleton; /* +0x270: derived name: the skeleton that holds it (FUN_00d49500) */
};

/* derived name: the bones' transforms made again (the old block given
 * back): one per bone, its position and rotation, the scale 1, 7 and its
 * name; then the table emptied and each bone's name set in it with the
 * bone's index, the bone pointed back at the skeleton (FUN_00d8ff70) */
// NONMATCHING: 847 bytes for 894 in a mini with leaf_00ebf3f0.cpp (round 1561D, 3 compiles, 76/210): the
// release, the transforms' loop (with FUN_00beee10 typed: its block's entries then fold +0x10 into each
// store) and the table's clear are the base's. Left: NameTable::set's open residual (func_004acae0.cpp,
// leaf_00aaadc0.cpp): the base carries &entry->next out of both allocate() paths (`lea r14, [rbx+0x10]`,
// `rax+0x20`) and stores the bucket's head through it; then the registers (this in r12 in the base)
void Object016ba630::rebuild()
{
    FUN_00ebf3f0(transforms);
    const unsigned count = array238.size();
    Transforms00beee10 *made = FUN_00beee10(0, count, 0);
    transforms = made;
    for (unsigned i = 0; i < made->count; ++i) {
        Bone00d49880 *bone = static_cast<Bone00d49880 *>(array238.at(i).get());
        Entry00c14000 &entry = made->entries[i];
        entry.transform.position = bone->position;
        entry.transform.rotation = bone->rotation;
        entry.transform.scale = Float4A(1.0f, 1.0f, 1.0f, 1.0f);
        entry.unknown30 = 7;
        entry.unknown34 = bone->name210.index;
    }
    if (table260.size())
        table260.clear();
    for (short i = 0; i < static_cast<short>(count); ++i) {
        Bone00d49880 *bone = static_cast<Bone00d49880 *>(array238.at(i).get());
        bone->skeleton = this;
        table260.set(bone->name210, bone->name210.index, i);
    }
}

/* FUN_00d49880 (called by FUN_0052a540 and FUN_00d8ff70): each node's world
 * rotation, position and scale from its parent's (the first node's its own
 * local ones): the rotation the parent's times the node's, the scale lane by
 * lane (the parent's w kept), the position the node's through the matrix of
 * the parent's rotation, scale and position (w 1); a node whose parent is not
 * a bone takes the identity */
// NONMATCHING: module-only (kindOf inlined: a mini with func_00503fb0.cpp), 58/149, 792 bytes
// against 811 (round 1551D, two compiles): the root's copies, the parent's walk and the found
// object tested after it, `this` and the count kept in the frame are the base's. Left: the parent's
// three vectors: the base copies each as one unaligned vector (`vmovups`, the scale `vmovdqu` with
// its lanes taken out), here as four 32-bit lanes (the copy constructors in the conditionals); with
// plain assignments in an if/else (compile 1) they are aligned vector copies (`vmovaps`) and `this`
// and the count stay in registers. Lead: a copy whose load alignment is the lane's (4) but which the
// SLP vectoriser still merges: the lanes copied through a Float4 view of the parent's transform.
// Round 1557D (one compile, single-unit 9/149 against this form's 25/149): the three fields as Float4
// give the parent's rotation and position the base's copies (`vmovups` load, `vmovaps` into the
// frame), but the fields then start at the node's data end (+0x238, not the registered +0x240) and
// the root's copies stop being vector copies; the base's +0x240 and its aligned root copies say the
// type is 16-aligned (or the node's data run to +0x240). Next: what in an aligned type's copy leaves
// the load at the lane's alignment (clang 3.7 CGExpr.cpp:2705-2720 with the fieldalign patch: a
// lane's alignment is the base lvalue's at its offset)
void Object016ba630::updateWorld()
{
    const unsigned count = array238.size();
    if (count == 0)
        return;
    static_cast<Bone00d49880 *>(array238.at(0).get())->rootPosition =
        static_cast<Bone00d49880 *>(array238.at(0).get())->position;
    static_cast<Bone00d49880 *>(array238.at(0).get())->rootRotation =
        static_cast<Bone00d49880 *>(array238.at(0).get())->rotation;
    static_cast<Bone00d49880 *>(array238.at(0).get())->rootScale =
        static_cast<Bone00d49880 *>(array238.at(0).get())->scale();
    for (unsigned i = 1; i < count; ++i) {
        Bone00d49880 *bone = static_cast<Bone00d49880 *>(array238.at(i).get());
        Bone00d49880 *parent = static_cast<Bone00d49880 *>(kindOf(bone->parent, D_5948eb8));
        const Float4A rotation = parent ? parent->rootRotation : Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        const Float4A position = parent ? parent->rootPosition : Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        const Float4A scale = parent ? parent->rootScale : Float4A(1.0f, 1.0f, 1.0f, 1.0f);
        Float4A product;
        FUN_013439c0(&product, &rotation, &bone->rotation);
        bone->rootRotation = product;
        bone->rootScale = Float4A(scale.x * bone->scale().x, scale.y * bone->scale().y,
                                  scale.z * bone->scale().z, scale.w);
        Matrix01343890 matrix;
        FUN_00206960(&matrix, rotation, scale.x, scale.y, scale.z, position);
        const Float4A &p = bone->position;
        bone->rootPosition = Float4A(p.x * matrix.rows[0].x + p.y * matrix.rows[1].x +
                                         p.z * matrix.rows[2].x + matrix.rows[3].x,
                                     p.x * matrix.rows[0].y + p.y * matrix.rows[1].y +
                                         p.z * matrix.rows[2].y + matrix.rows[3].y,
                                     p.x * matrix.rows[0].z + p.y * matrix.rows[1].z +
                                         p.z * matrix.rows[2].z + matrix.rows[3].z,
                                     1.0f);
    }
}
