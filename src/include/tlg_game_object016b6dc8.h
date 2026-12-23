/* src/include/tlg_game_object016b6dc8.h: the class whose vtable is at
 * 0x16b6dc8 (game region; docs/TARGETS.md). The fields' names are the
 * registration's ("PseudoConstraint", 0xc0 bytes, regs FUN_00b7e070
 * 0xb7f442); the others are derived. */
#ifndef TLG_GAME_OBJECT016B6DC8_H
#define TLG_GAME_OBJECT016B6DC8_H

#include "tlg_game_fieldvector.h"
#include "tlg_game_float2.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived name: the record slot 9 returns through the hidden pointer
 * (FUN_0139d9e0, which clears its first byte); its size is not traced */
struct Result016b6dc8_9 { /* derived name */
    bool valid;
    u8 unknown1[0x17];
};

/* derived name: the zero vector part of a rotation, a constant the unit sees */
static const Float3Data ROTATION_AXIS_ZERO = {0.0f, 0.0f, 0.0f};

/* derived names: a rotation as four floats, the type the registration
 * records as kind 7 sub 20 (srcPinRotation and dstAxisRotation here;
 * motorAngle at +0xa0 of the class at 0x16d1b90). Four-byte aligned:
 * dstAxisRotation is stored `vmovups` (0xb7e01d). Made from its four values,
 * or from a vector part copied lane by lane and w: the copy reaches the
 * link as integers (`mov qword [rbx+0x60], 0; mov dword [rbx+0x68], 0` at
 * 0xb7dfeb, merged as three int stores are), w a float stored after the
 * clear of +0x40 (0xb7e007). */
struct RotationVW { /* derived name */

    RotationVW(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}

    RotationVW(const Float3Data &v, float w_) : x(v.x), y(v.y), z(v.z), w(w_) {}

    float x;
    float y;
    float z;
    float w;
};

/* derived names: the class whose vtable is at 0x16b6dc8
 * (config/vtables.derived.base.txt, stored by its creator FUN_00b7dea0,
 * its complete destructor FUN_00b7f5f0 and the deleting ones of it and of
 * the three classes over it, vtables 0x16b6e28, 0x16b6e88, 0x16b6ee8, whose
 * slot 0 is FUN_00b7f5f0 too: their destructors are this one's), derived
 * from Object01343880. 0xc0 bytes (`mov edi, 0xc0` before operator new in
 * the creator); its fields as the creator sets them after the base's
 * constructor (FUN_00cb6310). Slot 7 (FUN_00b7fec0) is the first virtual
 * defined out of line, so its unit emits the vtable and both destructors. */
class Object016b6dc8 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creators (FUN_00b7dea0 and the three classes'): after
     * the base's constructor, the rotations the identity, the offsets and
     * the velocity zero, 1.0 for the pin offset, mass and gravity factor,
     * 0.95 damping (0xb7dfad to 0xb7e037) */
    Object016b6dc8(const Name &name)
        : Object01343880(name), flag(0), depth(0), unknown40(0), unknown48(0),
          srcPinRotation(ROTATION_AXIS_ZERO, 1.0f), srcPinOffset(0.0f, 0.0f, 0.0f, 0.0f),
          dstPinOffset(1.0f), dstAxisRotation(0.0f, 0.0f, 0.0f, 1.0f),
          linearVelocity(0.0f, 0.0f, 0.0f, 0.0f), mass(1.0f), gravityFactor(1.0f), damping(0.95f)
    {
    }

    /* the complete destructor FUN_00b7f5f0: the body is empty; the
     * reference is released, then the base's destructor is inlined.
     * FUN_00b7f710, slot 1, is the deleting one and holds this one inlined.
     * Defined in the class, so slot 7 is the class's first virtual defined
     * out of line. */
    virtual ~Object016b6dc8() {}

    /* slot 7, FUN_00b7fec0: named as the base's slot is (an override
     * carries the base's name); defined in leaf_00b7fec0.cpp */
    virtual void FUN_001af750();
    /* slot 5, FUN_00b7f820: not traced */
    virtual int FUN_000058a0(Object016b85e0 *node);
    /* slot 8, FUN_00b7fee0: not traced */
    virtual void slot8();
    /* slot 9, the record FUN_0139d9e0 returns; overridden by the three
     * classes over this one (FUN_00b807c0, FUN_00b818a0, FUN_00b823a0) */
    virtual Result016b6dc8_9 slot9();

  private:
    u32 flag; /* +0x34 */

  public:
    /* +0x38: how many constraints it hangs from, one after the other: the
     * list is kept by it (0xa0fb0e, 0xa0fef7), zero from the creator */
    u32 depth; /* derived name */

  private:
    void *unknown40; /* +0x40: null from the creator */
    void *unknown48; /* +0x48: null from the creator */

  public:
    /* +0x50: registered "Entity", the class of that name: a counted
     * reference, empty from the creator, released by the destructor: the
     * node the constraint hangs from (0xa0fa91: its components searched) */
    Ref00503fb0<Object016b85e0> held50;

  private:
    u8 unknown58[0x8];
    RotationVW srcPinRotation; /* +0x60 */
    Float4 srcPinOffset;       /* +0x70 */
    float dstPinOffset;        /* +0x80 */
    u8 unknown84[0xc];
    RotationVW dstAxisRotation; /* +0x90 */
    Float4 linearVelocity;      /* +0xa0 */
    float mass;                 /* +0xb0 */
    float gravityFactor;        /* +0xb4 */
    float damping;              /* +0xb8 */
};

/* derived name: 0xb7f890 (1,575 bytes, not written): a constraint moved on
 * by the time gone by (0xa10453: the object in rdi, the time in xmm0) */
void FUN_00b7f890(Object016b6dc8 *constraint, float elapsed);

/* derived names: the class whose vtable is at 0x16b6e28
 * (config/vtables.derived.base.txt), the type registered "PseudoChain"
 * under "PseudoConstraint" (0xc0 bytes, FUN_00b800c0 0xb80509) with the
 * field record "coneSize" at +0xbc, over Object016b6dc8 with slot 9 its own
 * (FUN_00b807c0, not written). Its destructor is empty and defined in
 * leaf_00b806b0.cpp, the class's key function: the vtable's slot 0 is the
 * base's complete destructor (0xb7f5f0, the empty destructor an alias of
 * it) and the deleting one, FUN_00b806b0 in slot 1, holds the base's body.
 * Built in line by its creator FUN_00b7ff00: the cone 45 (the 16-byte
 * constant stored at +0xb0, 0xb80080, with the base's mass, gravity factor
 * and damping). */
class Object016b6e28 : public Object016b6dc8 /* derived name */
{
  public:
    Object016b6e28(const Name &name) : Object016b6dc8(name), coneSize(45.0f) {}

    virtual ~Object016b6e28();
    virtual Result016b6dc8_9 slot9();

  private:
    float coneSize; /* +0xbc: "coneSize", in the base's tail */
};

/* derived names: the class whose vtable is at 0x16b6e88
 * (config/vtables.derived.base.txt), the type registered "PseudoSlide"
 * under "PseudoConstraint" (0xe0 bytes, FUN_00b81030 0xb815e7) with the
 * field records "slideRotation" at +0xc0 (kind 7, a vector) and "slideLimit"
 * at +0xd0 (kind 5, two floats), over Object016b6dc8 with slot 9 its own
 * (FUN_00b818a0, not written). The rotation is 16-byte aligned: it starts
 * at +0xc0, not in the base's tail at +0xbc, and the object is 0xe0 bytes
 * (the creator's `mov edi, 0xe0`, 0xb80e68). Its destructor is empty and
 * defined in leaf_00b81790.cpp, the class's key function: the vtable's slot
 * 0 is the base's complete destructor (0xb7f5f0, the empty destructor an
 * alias of it) and the deleting one, FUN_00b81790 in slot 1, holds the
 * base's body. Built in line by its creator FUN_00b80e50: the rotation the
 * identity (the base's constant for +0x90 stored again at +0xc0, 0xb80ff0)
 * and the limits -1 and 1 assigned whole (one 64-bit store at the unit
 * stage, apart from the rotation's four floats: one quadword, 0xb80ff8). */
class Object016b6e88 : public Object016b6dc8 /* derived name */
{
  public:
    Object016b6e88(const Name &name) : Object016b6dc8(name), slideRotation(0.0f, 0.0f, 0.0f, 1.0f)
    {
        slideLimit = Float2(-1.0f, 1.0f);
    }

    virtual ~Object016b6e88();
    virtual Result016b6dc8_9 slot9();

  private:
    FieldVector slideRotation; /* +0xc0: "slideRotation" */
    Float2 slideLimit;         /* +0xd0: "slideLimit" */
};

/* derived names: the class whose vtable is at 0x16b6ee8
 * (config/vtables.derived.base.txt), the type registered "PseudoHinge"
 * under "PseudoConstraint" (0xc0 bytes, FUN_00b81ca0 0xb820e9) with the
 * field record "hingeSize" at +0xbc, over Object016b6dc8 with slot 9 its own
 * (FUN_00b823a0, not written). Its destructor is empty and defined in
 * leaf_00b82290.cpp, the class's key function: the vtable's slot 0 is the
 * base's complete destructor (0xb7f5f0, the empty destructor an alias of
 * it) and the deleting one, FUN_00b82290 in slot 1, holds the base's body.
 * Built in line by its creator FUN_00b81ae0: the hinge 45 (the 16-byte
 * constant stored at +0xb0, 0xb81c60). */
class Object016b6ee8 : public Object016b6dc8 /* derived name */
{
  public:
    Object016b6ee8(const Name &name) : Object016b6dc8(name), hingeSize(45.0f) {}

    virtual ~Object016b6ee8();
    virtual Result016b6dc8_9 slot9();

  private:
    float hingeSize; /* +0xbc: "hingeSize", in the base's tail */
};

#endif
