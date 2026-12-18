/* src/include/tlg_game_object016bae38.h: the class whose vtable is at
 * 0x16bae38 (game region; docs/TARGETS.md), moved out of
 * leaf_00d885a0.cpp. Every name here is derived but the field names the
 * type registers. */
#ifndef TLG_GAME_OBJECT016BAE38_H
#define TLG_GAME_OBJECT016BAE38_H

#include "tlg_game_node.h"
#include "tlg_game_object0139d760.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16bae38
 * (config/vtables.derived.base.txt, stored by FUN_00d88310 FUN_00d885a0),
 * derived from Object016bab08 (tlg_game_object0139d760.h; slots 7 and 8 are
 * that class's): the type registered as "SwingExt" (0x598a630, 0x1d0 bytes,
 * parent WindRecvExt; regs.txt), its registered fields at their offsets
 * and kinds (1 an int, 4 a float, 7 four, 10 a name, 12 a reference). */
class Object016bae38 : public Object016bab08 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d88310 (0xd884cc to 0xd88563): the
     * base's constructor, the vptr, -1 four times at +0xf0, the reference
     * null, the flags zero, the rotations and the position (0, 0, 0, 1),
     * the move's scale 2, the lerp 1, the name empty. */
    Object016bae38(const Name &name)
        : Object016bab08(name), unknownF0(-1.0f, -1.0f, -1.0f, -1.0f), simFlags(0),
          simRot(0.0f, 0.0f, 0.0f, 1.0f), simPos(0.0f, 0.0f, 0.0f, 1.0f), moveScale(2.0f),
          unknown1a4(0), wRot(0.0f, 0.0f, 0.0f, 1.0f), wRotLerp(1.0f)
    {
    }

    /* leaf_00d885a0.cpp, the key function: that file emits the vtable */
    virtual ~Object016bae38();

    /* the swing stepped by the frame's time (FUN_0133f810 calls it for
     * each object of the type with +0x30 set: rdi the object, xmm0 the
     * time, 0x133fa27); not traced */
    void FUN_00d886b0(float elapsed);

    /* bit 0 of simFlags set when the point at +0x120 of the node that
     * holds it is farther than 5.7 from (x, y, z) (the square against
     * 32.49 at 0x14d328c, the squares of x and z added first), cleared when
     * it is not; nothing while bit 2 of Flags is clear (FUN_0133f810:
     * 0x133f9be to 0x133fa1c). derived name */
    void markFar(float x, float y, float z)
    {
        if (!(flags & 4))
            return;
        /* the distance squared in float: 5.7f * 5.7f is the base's
         * constant at 0x14d328c (c2 f5 01 42), one unit below 32.49f */
        const float far = 5.7f; /* derived name */
        const Float4A &at = node->unknown120;
        const float dx = at.x - x;
        const float dy = at.y - y;
        const float dz = at.z - z;
        if (dx * dx + dy * dy + dz * dz > far * far)
            simFlags |= 1;
        else
            simFlags &= ~1;
    }

  private:
    Float4 unknownF0;    /* +0xf0 */
    u8 unknown100[0x70]; /* +0x100: not stored by the constructor */
    /* +0x170: "SwingType", a counted reference, released by the destructor
     * (the pointer cleared, `cmp dword [r+8], 0xdeadc0de`, the count
     * dropped) */
    Ref00503fb0<Object016b9108> held170;
    int simFlags;       /* +0x178: "simFlags" */
    u8 unknown17c[0x4]; /* +0x17c: not stored by the constructor */
    Float4 simRot;      /* +0x180: "simRot" */
    Float4 simPos;      /* +0x190: "simPos" */
    float moveScale;    /* +0x1a0: "moveScale" */
    int unknown1a4;     /* +0x1a4 */
    u8 unknown1a8[0x8]; /* +0x1a8: not stored by the constructor */
    Float4 wRot;        /* +0x1b0: "wRot" */
    float wRotLerp;     /* +0x1c0: "wRotLerp" */
    /* +0x1c4: "particleName", released by the destructor (`mov eax,
     * [rbx+0x1c4]; shl 5`) */
    Name name1c4;
    u8 unknown1c8[0x8]; /* +0x1c8: not stored by the constructor (the type's 0x1d0 bytes) */
};

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x598a630]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type00503fb0 *D_598a630;

#endif
