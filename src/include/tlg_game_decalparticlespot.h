/* src/include/tlg_game_decalparticlespot.h: DecalParticleSpot, the decal of
 * a DecalParticleSpotGroup (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_DECALPARTICLESPOT_H
#define TLG_GAME_DECALPARTICLESPOT_H

#include "tlg_game_decal.h"

/* DecalParticleSpot (registered: 0xa0 bytes, parent Decal = Decal,
 * its field "alpha" at +0x94, FUN_007da900 at 0x7de5d9): its vtable at
 * 0x16cec58 (stored by its creator FUN_00b0d4c0 at 0xb0d628). Its complete
 * destructor has its own body empty, so the base destructor runs as a tail
 * call: slot 0 of the vtable, and slot 1 (0xc29a40) the deleting destructor
 * calling 0xc298a0 before operator delete. Built in line by the creator:
 * Decal's constructor, the vptr, alpha cleared, then Decal's alphathreshold
 * cleared and bit 9 of its flags set (`mov dword [rbx+0x70], 0; mov dword
 * [rbx+0x30], 0x21f` at 0xb0d635, the constructor's 0.5 and 31 not kept).
 * The group's frame (FUN_00b0da90) lowers alpha by the frame's time. */
class DecalParticleSpot : public Decal
{
  public:
    DecalParticleSpot(const Name &name) : Decal(name), alpha(0.0f)
    {
        alphathreshold = 0.0f;
        flags |= 0x200;
    }

    virtual ~DecalParticleSpot();

  public:
    float alpha; /* +0x94: "alpha" (registered) */
};

#endif
