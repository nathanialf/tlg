/* src/include/tlg_game_object016ad548.h: the class whose vtable is at
 * 0x16ad548 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AD548_H
#define TLG_GAME_OBJECT016AD548_H

#include "tlg_game_link0079ab40.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_value004af700.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived name: func_00790530.cpp's copy of VECTOR_W, which FUN_0078de30's
 * link is reset to (`mov rax, [0x5818330]; mov rcx, [0x5818338]`, stored
 * lane by lane); the constructor stands in leaf_0078e010.cpp, so it names
 * that unit's copy by its address */
extern const Vector4 D_5818330;

/* derived names: a 0x30-byte member of Object016ad548, 16-byte aligned: the
 * support of the path's point the object aims at (its value and the counted
 * object, null from its constructor: one memset with the Name before it),
 * the distance to it and the point the distance was taken from
 * (FUN_0078ecf0: the square root stored at +0x110, the point whole by an
 * aligned move at +0x120). reset() empties the reference by an exchange,
 * then clears the value and the distance and copies the vector at
 * 0x5818330. Link0079ab40 has the same shape with an int at +0x10. */
struct Link0078de30 /* derived name */
{
    Link0078de30() : unknown0(0) {}

    void reset() /* derived name */
    {
        held8.clear();
        unknown0 = 0;
        distance = 0.0f;
        point = Float4A(D_5818330);
    }

    /* the support's value and object, in the order of the members they set
     * (the value is read before the object's copy is raised, 0x78ed0c): the
     * object by compare-and-swap, then the value; the copy's reference is
     * released when the setter returns (0x78edf3, before the distance) */
    void setTarget(u64 value, Ref00503fb0<Object016b9108> object) /* derived name */
    {
        held8.set(object.get());
        unknown0 = value;
    }

    u64 unknown0;                            /* +0x0: the value of an edge's support (0x790362) */
    AtomicRef0045c470<Target00777cb0> held8; /* +0x8: released by the holder's destructor */
    float distance;                          /* +0x10 */
    u8 unknown14[0xc];
    Float4A point; /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16ad548
 * (config/vtables.derived.base.txt, stored by FUN_0078de30 FUN_0078e010), derived from
 * Object00774560: slots 2 to 22 are the base's or override them.
 * Its own fields are traced only where its destructor FUN_0078e010 tears them
 * down (the counted reference at +0x108, the Names at +0x138, +0xfc) and where FUN_0078ecf0 sets them;
 * the rest are not traced. */
class Object016ad548 : public Object00774560 /* derived name */
{
  public:
    Object016ad548(const Name &name); /* FUN_0078de30 */
    virtual ~Object016ad548();
    virtual void slot6(const Start00774760 *start); /* FUN_0078e160 (func_00790530.cpp) */
    virtual void slot9(const Start00774760 *step);  /* FUN_0078ef00 (func_00790530.cpp) */
    virtual void slot14(Pose0077bac0 *pose);        /* FUN_00790150 */
    virtual void slot17(Pose0077bac0 *pose);        /* FUN_00790260 */

  private:
    /* the edge's support taken, the distance from the edge's point to the
     * given one kept, and the point (leaf_0078ecf0.cpp); called by slot 6
     * (0x78e311, 0x78e897) with `this` in rdi, the edge in rsi and in rdx
     * the address of a point of the caller's own, filled whole before the
     * call (0x78e2e8, 0x78e309) */
    void FUN_0078ecf0(const PathPoint00b0bbf0 *edge, const Float4A &point); /* derived name */

    Name namefc; /* +0xfc: released by the destructor (`mov eax, [rbx+0xfc]; shl 5`) */
    /* +0x100: a link, reset by the constructor's body */
    Link0078de30 link100;
    /* +0x130, +0x134: zero and 0.5 from the constructor's body, one store
     * (`movabs rax, 0x3f00000000000000; mov [r15+0x130], rax`); the count
     * is unsigned (`cmovb` at 0x78e733, `dec ecx; jns` at 0x78e74a) */
    u32 unknown130;
    float unknown134;
    Name name138; /* +0x138: released by the destructor (`mov eax, [rbx+0x138]; shl 5`) */
};

#endif
