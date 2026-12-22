/* src/include/tlg_game_object016b1308.h: the class whose vtable is at
 * 0x16b1308 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1308_H
#define TLG_GAME_OBJECT016B1308_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_multibase.h"
#include "tlg_game_particleswing.h"

/* derived names: the class whose vtable is at 0x16b1308
 * (config/vtables.derived.base.txt; stored by FUN_00961800 and
 * FUN_0137ed70), over Class137ba70: the objects its slot 5 passes the call
 * on to (+0x40, +0x78 to +0xa0, counted references: the destructor releases
 * them) and the arrays of counted references at +0x48 (its slot 5 calls
 * each as a Class137ba70) and +0x60 ("ParticleObject", regs FUN_0092ddb0
 * 0x9340b5). Slots 9 to 11 are its own
 * (FUN_00964aa0, FUN_009643e0, FUN_009643f0). */
class Object016b1308 : public Class137ba70 /* derived name */
{
  public:
    /* "TricoParticleParameterTable" (regs FUN_0092ddb0 0x9340b5: 0xb0 bytes,
     * parent TricoParticleInstanceFactory; the factories' references at +0x40
     * and +0x78 to +0xa0, kind 12; the arrays at +0x48 and +0x60); inlined in
     * the creator FUN_00961800 (0x96190d to 0x9619c6): each array with its
     * lock word (+0x5c, +0x74) cleared, the references and +0xa8 cleared */
    Object016b1308(const Name &name) : Class137ba70(name), unknowna8(0) {}

    virtual ~Object016b1308();
    void FUN_0137ba50();
    virtual void slot9();        /* derived name; FUN_00964aa0, not traced */
    virtual bool slot10() const; /* derived name; FUN_009643e0: whether +0x98 holds an object */
    virtual void slot11();       /* derived name; FUN_009643f0, not traced */
    int FUN_009629c0(int version);

  private:
    Ref00503fb0<Class137ba70> child40;                    /* +0x40 */
    Array01343a80<Ref00503fb0<Class137ba70>> children48;  /* +0x48 */
    Array01343a80<Ref00503fb0<ParticleObject>> objects60; /* +0x60: "ParticleObject" */
    Ref00503fb0<Class137ba70> child78;                    /* +0x78 */
    Ref00503fb0<Class137ba70> child80;                    /* +0x80 */
    Ref00503fb0<Class137ba70> child88;                    /* +0x88 */
    AtomicRef0045c470<Class137ba70> child90;              /* +0x90: "TricoSwingObjectFactory" */
    Ref00503fb0<Class137ba70> child98;                    /* +0x98 */
    Ref00503fb0<Class137ba70> childa0;                    /* +0xa0 */
    int unknowna8;                                        /* +0xa8 */
};

#endif
