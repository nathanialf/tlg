/* src/include/tlg_game_object016b3f50.h: the class whose vtable is at 0x16b3f50
 * (game region; docs/TARGETS.md). The field names are the registration's (FlowAccumulator); the others are derived. */
#ifndef TLG_GAME_OBJECT016B3F50_H
#define TLG_GAME_OBJECT016B3F50_H

#include <float.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b3f50
 * (config/vtables.derived.base.txt, stored by its creator FUN_00ae9220 and
 * its destructor FUN_00ae9400), 0xa0 bytes (`mov edi, 0xa0` before
 * operator new in the creator). Its destructor is its key function (defined
 * out of line, leaf_00ae9400.cpp): the deleting one FUN_00ae95f0 calls it.
 * The creator clears +0x24 before the vptr and stores the kind there last
 * (Object016b9108Kind).
 * Its own slots: slot 5 the empty body at 0x1af750; slot 6 FUN_00c1b350. */
class Object016b3f50 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00ae9220: the base built from the name, the
     * vptr, the array cleared with its owner index and state, then the
     * body's kind 0x60 and the registered fields (0xae938d to 0xae93c5:
     * maxValueF FLT_MAX, maxValueI -1, maxValueV the vector at 0x153fbe0) */
    Object016b3f50(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x60;
        debugFlags = 0;
        flowFlags = 0;
        activeType = 0;
        initialValueF = 0.0f;
        minValueF = 0.0f;
        maxValueF = FLT_MAX;
        initialValueI = 0;
        minValueI = 0;
        maxValueI = -1;
        initialValueV = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        minValueV = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        maxValueV = Float4A(FLT_MAX, FLT_MAX, FLT_MAX, 1.0f);
    }

    virtual ~Object016b3f50();
    virtual void slot5(); /* derived name; the empty body at 0x1af750 */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    /* the registered fields (FlowAccumulator, regs FUN_005ccd60 0x5dfab0) */
    u32 debugFlags;        /* +0x28 */
    u32 flowFlags;         /* +0x2c */
    int activeType;        /* +0x30 */
    float initialValueF;   /* +0x34 */
    float minValueF;       /* +0x38 */
    float maxValueF;       /* +0x3c */
    int initialValueI;     /* +0x40 */
    int minValueI;         /* +0x44 */
    int maxValueI;         /* +0x48 */
    u8 unknown4c[0x4];     /* not traced */
    Float4A initialValueV; /* +0x50 */
    Float4A minValueV;     /* +0x60 */
    Float4A maxValueV;     /* +0x70 */
    /* +0x80 (FlowPlug): an array of references with its lock (the word at
     * +0x94), emptied to no capacity by the destructor, then torn down
     * (`call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array80;
    u8 unknown98[0x8]; /* not traced */
};

/* derived name: the type of Object016b3f50 (FlowAccumulator) */
extern Type00503fb0 *D_582e948;

#endif
