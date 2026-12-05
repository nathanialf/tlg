/* src/include/tlg_game_object016cdce0.h: the class whose vtable is at 0x16cdce0
 * (game region; docs/TARGETS.md). Every name here is derived but the
 * members', which are the type registration's strings. */
#ifndef TLG_GAME_OBJECT016CDCE0_H
#define TLG_GAME_OBJECT016CDCE0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the counted objects the arrays of references at +0x28,
 * +0x58, +0x88 and +0xb8 of the class below refer to, one class each;
 * nothing of them is traced but their base (each array's destructor is held
 * in line by the class's destructor, one call site of its own, where the
 * arrays of Object016b9108 between them call 0x134f620) */
class Item016cdce0a : public Object016b9108 /* derived name */
{
};

class Item016cdce0b : public Object016b9108 /* derived name */
{
};

class Item016cdce0c : public Object016b9108 /* derived name */
{
};

class Item016cdce0d : public Object016b9108 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16cdce0
 * (config/vtables.derived.base.txt, stored by FUN_009b6090 FUN_01385650), 0x150 bytes
 * (`mov edi, 0x150` before operator new in its creator FUN_009b5f30),
 * derived from Object016b9108 (its constructor 0x9b6090 first calls 0xcb6310, that
 * class's constructor). Eight arrays of counted references, then values the
 * constructor sets and a counted reference. */
class Object016cdce0 : public Object016b9108 /* derived name */
{
  public:
    Object016cdce0(const Name &name); /* 0x9b6090, its row named after it (D15) */

    /* the destructor is written in the class: the complete one, FUN_01385620,
     * is a jump to the base-object one, FUN_01385650 (the reference at
     * +0x140, the arrays last to first, then the root's destructor in line),
     * and the deleting one, FUN_01385630, calls it. The class has no key
     * function, so the constructor's unit (leaf_009b6090.cpp) emits the
     * vtable with them. */
    virtual ~Object016cdce0() {}

  private:
    Array01343a80<Ref00503fb0<Item016cdce0a>> reachHandParams;       /* +0x28 */
    Array01343a80<Ref00503fb0<Object016b9108>> reachHandCondition;   /* +0x40 */
    Array01343a80<Ref00503fb0<Item016cdce0b>> featherHandParams;     /* +0x58 */
    Array01343a80<Ref00503fb0<Object016b9108>> featherHandCondition; /* +0x70 */
    Array01343a80<Ref00503fb0<Item016cdce0c>> ledgeStandParams;      /* +0x88 */
    Array01343a80<Ref00503fb0<Object016b9108>> ledgeStandCondition;  /* +0xa0 */
    Array01343a80<Ref00503fb0<Item016cdce0d>> strokeHandParams;      /* +0xb8 */
    Array01343a80<Ref00503fb0<Object016b9108>> strokeHandCondition;  /* +0xd0 */
    /* the members from +0x28 are named by the type's registration (its field
     * records, FUN_002033c0, built before the FUN_00cbb0e0 call at 0x9ebd6b:
     * a kind, the offset and a name string each); kind 0x0c is the list or
     * reference, 0 an int, 4 a float, 7 four floats (+0x100 is kind 7 like
     * +0xf0, so +0x100 and +0x104 are floats; the constructor stores +0xf0
     * with vmovups: not known 16-aligned, a Float4) */
    int strokeHandEnableLimit; /* +0xe8: kind 0; 1 from the constructor */
    u8 unknownec[0x4];
    Float4 strokeHandQueryAabbSize;                     /* +0xf0: kind 7; (1, 0.5, 1, 1) */
    Float4 strokeHandQueryAabbOffset;                   /* +0x100: kind 7; (0, 1, 0, 1) */
    float crouchFittingRaycastRadius;                   /* +0x110: kind 4; 0.03 */
    float crouchFittingRaycastTop;                      /* +0x114: kind 4; 0.23 */
    float crouchFittingRaycastBottom;                   /* +0x118: kind 4; 0 */
    float crouchFittingPosInterpSpeed;                  /* +0x11c: kind 4; 20 */
    Float4 touchWallASVOffset;                          /* +0x120: kind 7; (0, 0.7, 0, 0) */
    Float4 touchWallASVScale;                           /* +0x130: kind 7; (0.5, 0.35, 0.5, 1) */
    Ref00503fb0<Object016b9108> captureSpineJointLimit; /* +0x140: kind 0x0c */
    int debugDraw; /* +0x148: kind 0 (descriptor byte 4 = 2); 0 */
};

#endif
