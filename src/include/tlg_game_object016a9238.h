/* src/include/tlg_game_object016a9238.h: the class whose vtable is at 0x16a9238
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9238_H
#define TLG_GAME_OBJECT016A9238_H

#include "tlg_game_name.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_pool00908fb0.h"
#include "tlg_math.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016a9238 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16a9238
 * (config/vtables.derived.base.txt, stored by FUN_003e7b30 FUN_003e7ca0), 0xc0 bytes
 * (`mov edi, 0xc0` before operator new in its creator FUN_003e79d0),
 * derived from Object01343880 (slots 5 to 8 are its; +0x28 and +0x30
 * cleared before the vptr's store) over Object016b9108 (its creator leaves
 * the type's record for that constructor). The field names are the type
 * registration's (the records before the creator's registration call).
 * Its constructor FUN_003e7b30 and its complete destructor FUN_003e7ca0
 * are in leaf_003e7ca0.cpp: the destructor closes the pool its reference
 * at +0xb0 holds and empties the reference, the array at +0x38 is
 * destroyed (0x134f620) and the base's part inlined; FUN_003e7ec0, slot 1,
 * is the deleting one. The rest is not traced. */
class Object016a9238 : public Object01343880 /* derived name */
{
  public:
    Object016a9238(const Name &name); /* FUN_003e7b30 */
    virtual ~Object016a9238();

    /* leaf_003e8300.cpp */
    void FUN_003e8300(const Array05943280<Owner00908fb0 *> &owners, u32 types);

    /* derived name: the obstacles' radii summed: in line at four sites
     * (0x3e82c0, 0x3e849a, 0x3eafd2 and 0x3eb131, the last not stored) */
    float sumOfRadii() const;

  private:
    u8 unknown34[0x4];

  public:
    /* +0x38: "Ai2Obstacle", an array of counted references (to
     * Object016a9200, the class registered under that name: FUN_003e7330
     * writes each one's radius); the lock word at +0x4c made free after the
     * owner's index (0x3e7b95) */
    Array01343a80<Ref00503fb0<Object016b9108>> Ai2Obstacle;

  private:
    int valid;     /* +0x50: "valid" */
    int unknown54; /* +0x54: 1 from the constructor; not traced */
    u8 unknown58[0x8];
    Float4A position; /* +0x60: zero from the constructor (`vmovaps`) */
    /* +0x70: (0, 0, 0, 1) from the constructor; FUN_003eadc0 stores it with
     * `vmovaps` (0x3eaf99) */
    Float4A rotation;
    u32 navmeshType;  /* +0x80: "navmeshType" */
    u32 unknown84[7]; /* +0x84: zero from the constructor; not traced */
    float radii;      /* +0xa0: the obstacles' radii summed (FUN_003e8300) */
    u32 launcher;     /* +0xa4: "launcher" */
    u32 attribute;    /* +0xa8: "attribute" */
    u8 unknownac[0x4];
    /* +0xb0: a counted reference to a pool, closed and emptied by the
     * destructor (FUN_003e7ca0) */
    AtomicRef0045c470<Pool016a9238> pool;
    u32 drawChara; /* +0xb8: "drawChara" */
    u32 unknownbc; /* +0xbc: zero from the constructor; not traced */
};

#endif
