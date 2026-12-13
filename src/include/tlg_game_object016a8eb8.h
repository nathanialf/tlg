/* src/include/tlg_game_object016a8eb8.h: the class whose vtable is at 0x16a8eb8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8EB8_H
#define TLG_GAME_OBJECT016A8EB8_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b9108.h"

/* derived names: the 0xb0-byte records of the array at +0x88, made with
 * new[] (the count in a 16-byte cookie: the records are aligned to 16): a
 * counted reference at +0x98, released by the record's destructor, last
 * record first; the rest is not traced */
struct Record003de840 { /* derived name */
    Float4A unknown0[9];
    u8 unknown90[0x8];
    Ref00503fb0<Object016b9108> held98; /* +0x98 */
    u8 unknowna0[0x10];
};

/* derived name: the class of the references at +0x48, one no other array
 * holds: their array's destructor is in line here (cookbook 6801) */
struct Element003de840 : Object016b9108 {};

class Object016a8eb8;

/* the function the constructor ends with (FUN_003dd060 0x3dd1fb, the object
 * in rdi): 0x79b bytes, not written; the registered fields at +0x38 to +0x40
 * and +0x94 / +0x98 are not stored before it */
void FUN_003de0a0(Object016a8eb8 *object);

/* derived names: the class whose vtable is at 0x16a8eb8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_003dd060
 * and its destructor FUN_003de840), CondorMoveRegulationExt by its
 * registration (0x57d1ec0: 0xa0 bytes, parent EntityExt: Object01343880,
 * whose slots 5 to 8 its vtable holds, 0x16a8ef0 to 0x16a8f08). The
 * destructor is the key function: FUN_003de840 the complete one,
 * FUN_003deb00 the deleting one. */
class Object016a8eb8 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_003dd060 (0x3dd16d to 0x3dd1fb): the
     * base's two fields, the arrays empty on the calling thread's heap, the
     * int between them zero, then FUN_003de0a0 */
    Object016a8eb8(const Name &name) : Object01343880(name), unknown60(0)
    {
        FUN_003de0a0(this);
    }

    virtual ~Object016a8eb8();

  private:
    float checkInterval; /* +0x38 */
    float minNmWidth;    /* +0x3c */
    u32 debugFlags;      /* +0x40 */
    u8 unknown44[0x4];
    Array01343a80<Ref00503fb0<Element003de840>> objects48; /* +0x48 */
    u32 unknown60;                                         /* +0x60: zero from the constructor */
    Array01343a80<u32> unknown68;                          /* +0x68 */
    u8 unknown80[0x8];
    Record003de840 *records; /* +0x88 */
    u8 unknown90[0x4];
    float geoOffsetY; /* +0x94 */
    u32 dispFlags;    /* +0x98 */
};

static_assert(sizeof(Object016a8eb8) == 0xa0, "the creator's operator new size");

#endif
