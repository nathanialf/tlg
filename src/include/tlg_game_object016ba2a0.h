/* src/include/tlg_game_object016ba2a0.h: the class whose vtable is at
 * 0x16ba2a0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BA2A0_H
#define TLG_GAME_OBJECT016BA2A0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16ba2a0
 * (config/vtables.derived.base.txt; built by FUN_00c82620): two counted
 * references at +0x60 and +0x68 and two locked arrays of references at +0x70
 * and +0x88 (each lock made free, 0xc82796 and 0xc827da), torn down after
 * its destructor's body has called FUN_00d42320 on the object.
 * FUN_00d42860, slot 1, is the deleting destructor. 0xb0 bytes (operator
 * new's argument at 0xc8272e). */
class Object016ba2a0 : public Counted00c14bc0 /* derived name */
{
  public:
    /* in line in FUN_00c82620 (0xc8273d to 0xc828a6): the members, then the
     * matrix the identity, the vector zero, the first reference emptied by
     * compare-and-swap and the last word cleared */
    Object016ba2a0()
    {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                matrix10[i][j] = i == j ? 1.0f : 0.0f;
        unknown50 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        held60.set(0);
        unknowna0 = 0;
    }

    virtual ~Object016ba2a0();

    /* FUN_00d42880 (called by FUN_00c82620): emptied by
     * FUN_00d42320, then the object FUN_00c36880 makes in mode 1 under the
     * name (a copy of it, the empty name for none) held at +0x60, the
     * reference at +0x68 and the int at +0xa0; 1 */
    int FUN_00d42880(const char *name, int width, int height, int unknown54,
                     Object016b9108 *reference, int unknowna0); /* derived name */

  private:
    u8 unknownc[0x4];                   /* +0xc: not stored by the constructor */
    float matrix10[4][4];               /* +0x10: the identity from the constructor */
    Float4A unknown50;                  /* +0x50: zero from the constructor */
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
    Ref00503fb0<Object016b9108> held68; /* +0x68 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown70; /* +0x70 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown88; /* +0x88 */
    int unknowna0;                                        /* +0xa0: set by FUN_00d42880 */
};

void FUN_00d42320(Object016ba2a0 *object); /* derived name */

#endif
