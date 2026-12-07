/* src/include/tlg_game_object00eb3c90.h: the class whose vtable is at
 * 0x16be9a8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00EB3C90_H
#define TLG_GAME_OBJECT00EB3C90_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013b9d70.h"

/* derived names: the class built by its constructor FUN_00eb3c90
 * (config/vtables.derived.base.txt names it from that constructor's vtable
 * store), over Object016ba8e0 (the constructor first calls that class's,
 * FUN_00d5f7d0). 0x328 bytes (FUN_00eb3c60's operator new). Slot 2
 * (FUN_00eb45d0) and slot 3 (FUN_00eb40d0) override the base's; slot 3 calls
 * the base's first and sets +0x2bc at its end. The destructor is the class's
 * key function (leaf_00eb3fb0.cpp), so that unit emits the vtable and the
 * destructors. */
class Object00eb3c90 /* derived name */ : public Object016ba8e0
{
  public:
    Object00eb3c90();
    virtual ~Object00eb3c90();
    virtual void FUN_00d5fad0();                           /* derived name; slot 2, FUN_00eb45d0 */
    virtual void FUN_00d5fb70();                           /* derived name; slot 3, FUN_00eb40d0 */
    virtual void FUN_00d61250();                           /* derived name; slot 4, FUN_00ebbba0 */
    virtual void FUN_00d62ae0();                           /* derived name; slot 5, FUN_00ebdda0 */
    virtual void FUN_00eb52c0();                           /* derived name; slot 6 */
    virtual void FUN_00ebdeb0(u32 category, float volume); /* derived name; slot 7 */
    virtual float FUN_0007fac0();                          /* derived name; slot 8, FUN_00ebe0a0 */
    virtual void FUN_00ebe080(bool value);                 /* derived name; slot 9 */
    virtual void FUN_00ebe090(bool value);                 /* derived name; slot 10 */
    virtual void FUN_00eb6220() const;                     /* derived name; slot 19 */
    virtual void FUN_00ebe2a0(const char *name, float value); /* derived name; slot 24 */

  private:
    u8 unknown298[0x24];
    /* +0x2bc: false from the constructor, set at the end of slot 3; the
     * destructor runs slot 3 while it is clear */
    bool finished2bc;
    u8 unknown2bd[0xb];
    Array01343a80<Ref00503fb0<Object016b9108>> references2c8; /* +0x2c8 */
    u8 unknown2e0[0x8];
    float doppler2e8; /* +0x2e8: the "DopplerValue" FUN_00ebe2a0 is given */
    u8 unknown2ec[0x10];
    Name name2fc; /* +0x2fc */
    u8 unknown300[0x28];
};

#endif
