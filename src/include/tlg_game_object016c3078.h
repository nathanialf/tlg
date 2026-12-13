/* src/include/tlg_game_object016c3078.h: the class whose vtable is at 0x16c3078 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C3078_H
#define TLG_GAME_OBJECT016C3078_H

#include "tlg_game_object016b8040.h"

/* derived names: the class whose vtable is at 0x16c3078
 * (config/vtables.derived.base.txt, stored by FUN_0129a790 FUN_0129ab40), over
 * Behavior00c1a0c0, BhvModuleImplementation (its creator FUN_0129a790 clears the int at +0x24 and the
 * holder at +0x28 before the vptr store), with four locked arrays of counted references at +0x30 to +0x78, destroyed last first after the loop (the calls of Array05943280<Ref00503fb0<Object016b9108>>::~Array05943280 from +0x78 down). 0x90 bytes (`mov edi, 0x90` before operator
 * new in the creator). FUN_0129ae90, slot 1, is the deleting destructor. The
 * destructor of FUN_00f707b0 (leaf_00f707b0.cpp) with these members. */
class Object016c3078 : public Behavior00c1a0c0 /* derived name */
{
  public:
    Object016c3078(const Name &name) : Behavior00c1a0c0(name) {}

    virtual ~Object016c3078();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_0129a9e0 */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
    /* derived name; FUN_0129a9d0 (leaf_0129a9d0.cpp), the name string */
    virtual const char *moduleName();

  private:
    Array01343a80<Ref00503fb0<Object016b9108>> refs30; /* +0x30 */
    Array01343a80<Ref00503fb0<Object016b9108>> refs48; /* +0x48 */
    Array01343a80<Ref00503fb0<Object016b9108>> refs60; /* +0x60 */
    Array01343a80<Ref00503fb0<Object016b9108>> refs78; /* +0x78 */
};

#endif
