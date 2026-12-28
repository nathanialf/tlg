/* src/include/tlg_game_object00c1b7f0.h: the class whose destructor is
 * 0xc1b7f0, the part its 59 derived classes hold at +0x40, and the array of
 * named objects such an object is entered in (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00C1B7F0_H
#define TLG_GAME_OBJECT00C1B7F0_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_frame.h"
#include "tlg_game_hits013685a0.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_transform00c14000.h"
#include "tlg_game_vector.h"
#include "tlg_simd.h"

/* derived names: the class whose complete destructor is 0xc1b7f0 (its row
 * named for it, D15; its vtable is at 0x16b8118, stored by FUN_00c1b680 and
 * that destructor). The destructor stores that vtable, releases the Name at
 * +0x28, then stores 0x16b9118 and releases the Names at +0x10 and +0xc: the
 * class is over Object016b9108, whose slots 2 to 4 its vtable repeats. The
 * destructor is the key function (leaf_00c1b7f0.cpp); the fields
 * from +0x2c are not traced. */
class Object00c1b7f0 : public Object016b9108 /* derived name */
{
  public:
    /* defined in the class's unit (leaf_00c1b7f0.cpp) and inlined by the
     * link in the constructors of its derived classes (FUN_012a7b10): the
     * base's constructor, the vptr, then the int, the Name and the pointer,
     * each zero */
    Object00c1b7f0(const Name &name);

    virtual ~Object00c1b7f0();

  private:
    int unknown24; /* +0x24: zero from the constructor; not traced */
    Name name28;   /* +0x28: released by the destructor (`mov eax, [rbx+0x28]; shl 5`) */
    u8 unknown2c[0x4];
    void *unknown30; /* +0x30: null from the constructor; not traced */
    /* the data ends at +0x38: the class at 0x16bd6a0 (FUN_00e0de00) keeps
     * its own Names at +0x38 to +0x44 */
};

/* the 0xb0-byte element of the array at +0x0 of Element013cd320: a query's
 * start, end and result (tlg_game_part0134af20.h), made with new[] (its
 * count at -8) and its reference at +0x98 released when the element is
 * destroyed (FUN_013cd5c0's delete[]: `mov rbx, [rax-0x18]; ...; mov qword
 * [rax-0x18], 0` walking down from the end); FUN_013cdc40 reads its two
 * points */
class Member013455b0;

/* derived names: the 0x28-byte element of the array at +0x108 of
 * Object013cd320: an array made with new[] at +0x0 (FUN_013cd5c0 reads its
 * count at -8 of the pointer) and a counted reference at +0x18, released
 * when the element is destroyed (0x13cd39a: `lea rcx, [rcx+rcx*4]; mov
 * r15, [rax+rcx*8+0x18]`). The rest is not traced. */
struct Element013cd320 {      /* derived name */
    Member013455b0 *unknown0; /* +0x0: deleted and cleared by FUN_013cd5c0 */
    int unknown8;             /* +0x8: tested before the element is handed on (0x10ea3fa) */
    int unknownc; /* +0xc: cleared with +0x0 and +0x8 by FUN_013cd5c0 (one 16-byte store) */
    u8 unknown10[0x4];
    int unknown14;                   /* +0x14 */
    Ref00503fb0<Hits013685a0> ref18; /* +0x18: what the rays are cast against and hit */
    int unknown20; /* +0x20: tested before FUN_013cdc40 is given the element (0x10ea432) */
    u8 unknown24[0x4];
};

/* derived names: the 0x40-byte element of the array Object013cd320 makes at
 * +0x130 (0x10ea2db: a vector zero, the unit's VECTOR_W and a vector zero,
 * 16 bytes apart; the pointer at +0x30 set after, to the byte of the array
 * at +0x138 with the same index) */
struct Slot013cd320 { /* derived name */

    Slot013cd320()
    {
        _mm_store_ps(&position.x, _mm_setzero_ps());
        _mm_store_ps(&rotation.x, VECTOR_W.v);
        _mm_store_ps(&unknown20.x, _mm_setzero_ps());
    }

    /* the pose with its parents' applied, kept until the pose changes */
    Float4A position;  /* +0x0 */
    Float4A rotation;  /* +0x10 */
    Float4A unknown20; /* +0x20 */
    /* +0x30: bit 0 says the position is to be made again, bit 1 the rotation
     * (FUN_013ce2d0 and FUN_013ce660 test, make and clear them: `test byte
     * [rcx], 1` at 0x13ce313, `and byte [rax], 0xfe` at 0x13ce61f; 2 and
     * 0xfd at 0x13ce685 and 0x13ce863) */
    u8 *state;
};

/* derived names: a model's poses with their parents' applied (the callers
 * of FUN_013d0160 pass the one at +0x120 of Object013cd320): the model, the
 * count, the slots and their marks, made together; the pointers null until
 * then */
struct BoneMarks013d0160 { /* derived name */

    BoneMarks013d0160() : model(0), poses(0), states(0) {}

    /* the slots and their marks made for a model of `size` bones, each slot
     * given its mark, then every mark set to 7 (0x1036213 to 0x1036317,
     * 0x10ea297 to 0x10ea383: `mov rdx, r15`, the count not read again) */
    void make(Model0148a5e0 *made, int size) /* derived name */
    {
        model = made;
        count = size;
        poses = new Slot013cd320[size];
        states = new u8[size];
        /* the slot is found ahead of its mark (0x10362d5, 0x10362dc) */
        for (int i = 0; i < size; ++i) {
            Slot013cd320 &slot = poses[i];
            slot.state = &states[i];
        }
        memset(states, 7, size);
    }

    Model0148a5e0 *model; /* +0x0 */
    int count;            /* +0x8 */
    u8 unknownc[0x4];
    Slot013cd320 *poses; /* +0x10: made with new[] */
    u8 *states;          /* +0x18: a mark for each slot, made with new[] */
};

/* derived name: the pose `index` and every pose below it marked with `bits`
 * (func_00f509e0.cpp) */
void FUN_013d0160(BoneMarks013d0160 *self, int index, u8 bits);

class Owner00f707b0;
struct Body0059d4e0;   /* tlg_game_mover0059d4e0.h */
struct Limits0059d4e0; /* tlg_game_mover0059d4e0.h */
struct Second0059d4e0; /* tlg_game_mover0059d4e0.h */
class Object016d2178;  /* tlg_game_object016d2178.h: the registered "Ragdoll" */
struct Target0059d4e0; /* tlg_game_mover0059d4e0.h */

/* derived names: the first records of a target, null for none, set from a
 * reference held for the reads (FUN_013cd810: the pair's address formed
 * before the reference is copied, both cleared in one store after) */
struct Records013cd810 {    /* derived name */
    Limits0059d4e0 *limits; /* +0x0 */
    Second0059d4e0 *second; /* +0x8 */

    void read(Ref00503fb0<Target0059d4e0> target); /* derived name: leaf_013cd810.cpp */
};
struct Context016b4560; /* tlg_game_base016b4560.h */
struct Object01343880;

/* derived names: the second base, at +0x40, of the 59 classes over
 * Object00c1b7f0 whose destructors call 0x13cd320 on it (`lea rdi,
 * [r14+0x40]; call 0x13cd320`, 59 sites and no other caller: the row named
 * as its destructor, D15). No vptr. A base, not a member: its vectors make
 * it 16-byte aligned, its 0x154 bytes end at +0x194 and the derived class's
 * fields begin there, in its tail padding; the derived vptr is stored after
 * it is built and before those fields are (FUN_012a7b10: the fields' zeros
 * from +0x194 one clear with the ints after the vptr). The destructor calls
 * FUN_013cd5c0 on the object, deletes the arrays at +0x130 and +0x138 and
 * clears the two pointers; then the members go: the array at +0x108, the
 * blocks of the four arrays at +0xa8, +0x90, +0x78 and +0x60 (0x18 bytes
 * each; their elements are not traced) and the Name at +0x30. It begins
 * with the node's model (FUN_013cd810) and the lookups over it (FUN_013cde10
 * is given its address, `lea rdi, [r13+0x40]` at 0xf301eb; FUN_013e8390 looks
 * a joint up through it). The fading states read their model's poses through
 * it: a pointer to a model is converted to it with a null check at 0xf6aafe,
 * 0xfa5dcc, 0x1025422 and 0x1275c22, as to a base class. */
class Object013cd320 : public Skeleton0148a5e0 /* derived name */
{
  public:
    /* inlined in the constructors of the classes over it, in the unit of
     * each: the Name at +0x30 empty, the frame at +0x40 zero and the
     * w axis (the including unit's own copy of VECTOR_W:
     * FUN_012a7b10's `vmovaps xmm0, [0x5ad8dc0]`, func_012a9c00.cpp's), the
     * five arrays empty (each with the calling thread's heap and its lock
     * free), the pointers null */
    Object013cd320() {}

    ~Object013cd320();

    void FUN_013cd5c0(); /* derived name: called first by the destructor; not traced */
    /* derived names: called by FUN_010e9860 with the context, the owner, a
     * Name and whether the pass is not 2 (an int: `test r14d, r14d`) */
    void FUN_013cd810(Context016b4560 *context, Owner00f707b0 *owner, const Name &name, int flag);
    void FUN_013cdc40(Element013cd320 *element); /* derived name: leaf_013cdc40.cpp */

    /* the slots made for the model at +0x0 and the count at +0x10
     * (FUN_010e9860 at 0x10ea297) */
    void makeSlots() /* derived name */
    {
        world.make(model, count10);
    }

    /* derived name: an entry's rotation, the object read before the index
     * (FUN_01174f80 at 0x1174fc5 to 0x1174fd0, its copy FUN_00fe1740) */
    Float4A &entryRotation(int index) /* derived name */
    {
        return poses[index].transform.rotation.xyzw;
    }

    const Joint0148a5e0 *bone(int index) const /* derived name */
    {
        return model->joints.at(index).get();
    }

    /* the position and rotation of a pose of `poses` with its parents'
     * applied, each made again when its slot says so (func_00f509e0.cpp) */
    void FUN_013ce2d0(Float4A *position, int index, const Entry00c14000 *poses); /* derived name */
    void FUN_013ce660(Quaternion *rotation, int index,
                      const Entry00c14000 *poses); /* derived name */

    /* derived name: the pose's rotation set to `rotation` made unit (the
     * identity when it is too short to), then the pose and those below it
     * marked when asked (FUN_013d0470, FUN_00fdf160: `test r8d, r8d` before
     * the call at 0xfe0632) */
    void setRotation(int index, const Float4A &rotation, bool mark)
    {
        /* the pose's place is taken ahead of the lanes' reads (FUN_01035ba0: 0x10399b1 and
         * 0x10399bc ahead of 0x10399c0, 0x1039ae9 and 0x1039af4 ahead of 0x1039af8) */
        Float4A &out = poses[index].transform.rotation.xyzw;
        const float length2 = dotLanes(rotation, rotation);
        Float4A q;
        if (length2 > VECTOR_EPSILON_SQ_VALUE) {
            const float scale = 1.0f / sqrtf(length2);
            q.set(rotation[0] * scale, rotation[1] * scale, rotation[2] * scale,
                  rotation[3] * scale);
        } else {
            q = Float4A(VECTOR_W);
        }
        out.x = q.x;
        out.y = q.y;
        out.z = q.z;
        out.w = q.w;
        if (mark)
            FUN_013d0160(&world, index, 2);
    }

    /* every slot's byte set to 7 (0x10ea03a) */
    void resetSlots() /* derived name */
    {
        memset(world.states, 7, count10);
    }

    /* derived names: bodies in line in FUN_013e5710 (leaf_013e5710.cpp): whether the body's target
     * plays a demo; whether the demo's component gives an offset; whether either component does; the
     * offset: the demo's at the instance's rate, else the game's own while it is on, else zero */
    bool isDemoPlaying() const;
    bool isDemoOffsetOn() const;
    int isWalkOffsetOn() const;
    void walkOffset(Float4A &out) const;

  public:
    Object016d2178 *rig8; /* +0x8: the node's ragdoll (FUN_013cd810) */
    int count10;          /* +0x10: the count of slots, from the transform at the context's top */
    u8 unknown14[0x4];
    Context016b4560 *context18; /* +0x18: the context FUN_013cd810 is given */
    Body0059d4e0 *body20;       /* +0x20: the context's body */
    Owner00f707b0 *owner28;     /* +0x28: its rates read by FUN_010e9860 */

    Name name30; /* +0x30: the name of its rate in the owner (FUN_013d5f10) */
    u8 unknown34[0xc];
    /* +0x40: the frame a root's pose is under, over its model's position and
     * rotation (FUN_013ce2d0, FUN_013ce660) */
    Frame016c1128 rootFrame;

  private:
    /* +0x60, +0x78, +0x90, +0xa8: four arrays, each with its lock; their
     * blocks released by the destructor, their elements not traced */
    Array01343a80<u8> array60;
    Array01343a80<u8> array78;
    Array01343a80<u8> array90;
    Array01343a80<u8> arraya8;

  public:
    /* +0xc0 to +0xd8: the components of four types the derived class finds
     * on its node (FUN_010e9860) */
    Object01343880 *componentc0;
    Object01343880 *componentc8;
    Object01343880 *componentd0;
    Object01343880 *componentd8;
    /* +0xe0 to +0x100: set by FUN_013cd810 from the context */
    Records013cd810 recordse0; /* +0xe0: the first records of the body's target */
    Body0059d4e0 *bodyf0;      /* +0xf0: the context's body again */
    void *unknownf8;           /* +0xf8: the context's +0x18 */
    Entry00c14000 *poses;      /* +0x100: the entries of the block at the context's top */
    Array01343a80<Element013cd320> array108; /* +0x108 */

    BoneMarks013d0160 world; /* +0x120: the poses with their parents' applied */

  private:
    u8 unknown140[0x14];
};

/* derived names: an object of those classes under the name it was made for:
 * the 16-byte element of the array at +0xd8 of the owner (FUN_00fc5680 looks
 * a name up in it at 0xfc56e7, `cmp [rcx+rdi+8], edx`, and appends the
 * object it made with the array's push FUN_00f516f0; an object's destructor
 * looks itself up, `cmp [r12+rcx], r14` at 0xf1a997) */
struct Entry00f516f0 { /* derived name */

    bool operator==(const Object00c1b7f0 *other) const
    {
        return object == other;
    }

    Object00c1b7f0 *object; /* +0x0 */
    Name name;              /* +0x8 */
};

/* the owner's array of them; an object keeps a pointer to the array it is
 * in (FUN_00fc5680: `mov [rsi+0x1d8], rbx` at 0xfc5788) and takes itself
 * out in its destructor */
/* the append is compiled once, in its own unit (FUN_00f516f0), and called
 * by each of the 52 functions that register an object */
extern template void Array05943280<Entry00f516f0>::push(const Entry00f516f0 &);

class Registry00f516f0 : public Array05943280<Entry00f516f0> /* derived name */
{
  public:
    void remove(const Object00c1b7f0 *object) /* derived name */
    {
        int index = find(object);
        if (index >= 0)
            removeAt(index);
    }
};

/* derived names: what several of those classes hold while they are active
 * and let go of in their destructors: an object released through slot 3 of
 * its vtable where it is set, the pointer cleared either way (FUN_0101ece0: `mov rdi,
 * [r14+0x258]; test rdi, rdi; je; mov rax, [rdi]; call [rax+0x18]; mov
 * [r14+0x258], 0`). The other slots are not traced. */
class Released0101ece0 /* derived name */
{
  public:
    virtual void slot0();   /* derived name; not traced */
    virtual void slot1();   /* derived name; not traced */
    virtual void slot2();   /* derived name; not traced */
    virtual void release(); /* derived name: slot 3 */
};

/* derived names: the 0xa0-byte element of the array several of those
 * classes hold: a Name at +0x0, released for each element when the array is
 * destroyed (FUN_0101ece0: `lea rdx, [rcx+rcx*4]; shl rdx, 5; mov ecx,
 * [r13+rdx]` at 0x101ee63). The rest is not traced. */
struct Element0101ece0 { /* derived name */
    Name name;           /* +0x0 */
    u8 unknown4[0x9c];
};

#endif
