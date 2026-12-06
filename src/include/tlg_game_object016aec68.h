/* src/include/tlg_game_object016aec68.h: the class whose vtable is at 0x16aec68
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AEC68_H
#define TLG_GAME_OBJECT016AEC68_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0082f900.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16aec68
 * (config/vtables.derived.base.txt, stored by FUN_008373c0 FUN_00837640), 0x280 bytes
 * (`mov edi, 0x280` before operator new in its creator FUN_00830e50),
 * derived from Object0082f900 (tlg_game_object0082f900.h: the constructor
 * 0x8373c0 holds that class's in line, the fields +0x28 to +0x40 and the
 * mark at +0x16, and the destructor ends in a jump to 0x82f900). Its fields
 * are traced where the destructor FUN_00837640 (leaf_00837640.cpp) tears
 * them down: eighteen counted references, the manager's flag at +0x1b8 and
 * an array of counted references at +0x260 (0x134f620); the rest, floats
 * and ints from the constructor, are not traced. */
class Object016aec68 : public Object0082f900 /* derived name */
{
  public:
    Object016aec68(const Name &name); /* 0x8373c0, its row named after it (D15) */
    virtual ~Object016aec68();

  private:
    Ref00503fb0<Object016b9108> held48; /* +0x48 */
    Ref00503fb0<Object016b9108> held50; /* +0x50 */
    Ref00503fb0<Object016b9108> held58; /* +0x58 */
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
    u8 unknown68[0xb0];
    Ref00503fb0<Object016b9108> held118; /* +0x118 */
    Ref00503fb0<Object016b9108> held120; /* +0x120 */
    Ref00503fb0<Object016b9108> held128; /* +0x128 */
    u8 unknown130[0x70];
    Ref00503fb0<Object016b9108> held1a0; /* +0x1a0 */
    Ref00503fb0<Object016b9108> held1a8; /* +0x1a8 */
    Ref00503fb0<Object016b9108> held1b0; /* +0x1b0 */
    /* +0x1b8: set while the manager (tlg_game_target004ad600.h) holds a
     * count for the object; the destructor gives both counts back */
    int managerHeld;
    u8 unknown1bc[0x1c];
    Ref00503fb0<Object016b9108> held1d8; /* +0x1d8 */
    Ref00503fb0<Object016b9108> held1e0; /* +0x1e0 */
    Ref00503fb0<Object016b9108> held1e8; /* +0x1e8 */
    Ref00503fb0<Object016b9108> held1f0; /* +0x1f0 */
    Ref00503fb0<Object016b9108> held1f8; /* +0x1f8 */
    Ref00503fb0<Object016b9108> held200; /* +0x200 */
    Ref00503fb0<Object016b9108> held208; /* +0x208 */
    Ref00503fb0<Object016b9108> held210; /* +0x210 */
    u8 unknown218[0x48];
    Array01343a80<Ref00503fb0<Object016b9108>> references260; /* +0x260 */
    u8 unknown278[0x8];
};

#endif
