/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016adf60.h"

/* derived name: not traced; reads the reference at +0xe8 (0x7b2c11) */
void FUN_007b2c00(Object016adf60 *self);

// NONMATCHING: _ZN14Object016adf60C1ERK4Name (0x7b2850): the two x axes at +0x8c and +0x9c: the
// base stores each as one 16-byte integer vector (`mov eax, 0x3f800000; vmovd xmm2, eax`, the
// copies of FLOAT4_X vectorized at the unit stage, then folded by the link) and +0x84/+0x88 as one
// 8-byte store; the build copies FLOAT4_X as scalars at the unit stage and the link merges
// +0x80 to +0x9f into one 32-byte store. The rest is equal in the whole module.
/* derived names: the constructor (FUN_007b2850): the bases' constructors
 * inlined, the members set, the reference at +0xe8 set to a new object of
 * room 0x80, +0xf0 and +0x120 set again and the two ints at +0x5c and +0x60
 * cleared through their setters */
Object016adf60::Object016adf60(const Name &name)
    : Object016cb7d0(name), unknown80(0), unknown84(0), unknown88(0), unknown8c(FLOAT4_X),
      unknown9c(FLOAT4_X), rotationb0(0.0f, 0.0f, 0.0f, 1.0f), rotationc0(0.0f, 0.0f, 0.0f, 1.0f),
      unknownd0(1.0f), unknownd4(0), unknowndc(0), unknowne0(0), unknownf0(0), unknown120(-1.0f),
      unknown124(0)
{
    unknowne8.set(FUN_00c63220(0x80));
    unknownf0 = 0;
    unknown120 = 0.1f;
    setUnknown5c(0);
    setUnknown60(0);
}

/* derived names: the complete destructor: FUN_007b2c00 first, then the
 * reference at +0xe8 released and the base's destructor run as a tail call;
 * FUN_007b2b40, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016adf60::~Object016adf60()
{
    FUN_007b2c00(this);
}
