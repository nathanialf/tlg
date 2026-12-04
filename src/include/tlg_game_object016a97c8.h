/* src/include/tlg_game_object016a97c8.h: the class whose vtable is at 0x16a97c8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A97C8_H
#define TLG_GAME_OBJECT016A97C8_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16a97c8
 * (config/vtables.derived.base.txt, stored by FUN_00405170 FUN_004066c0), 0x220 bytes
 * (`mov edi, 0x220` before operator new in its creator FUN_00405010),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor); the classes between are not traced. Its constructor
 * FUN_00405170 is not written, and its fields are not traced. */
class Object016a97c8 : public Object016b9108 /* derived name */
{
  public:
    Object016a97c8(const Name &name); /* FUN_00405170 */
    virtual ~Object016a97c8();

  private:
    /* derived name: two Names, five of them at +0x78 (the destructor's
     * loop, `add rbx, -8`, the second Name of each before the first) */
    struct Pair004066c0 {
        Name first;  /* +0x0 */
        Name second; /* +0x4 */
    };

    Name name24; /* +0x24 */
    Name name28; /* +0x28 */
    Name name2c; /* +0x2c */
    Name name30; /* +0x30 */
    Name name34; /* +0x34 */
    Name name38; /* +0x38 */
    Name name3c; /* +0x3c */
    Name name40; /* +0x40 */
    Name name44; /* +0x44 */
    Name name48; /* +0x48 */
    Name name4c; /* +0x4c */
    Name name50; /* +0x50 */
    Name name54; /* +0x54 */
    Name name58; /* +0x58 */
    u8 unknown5c[0x4];
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
    Ref00503fb0<Object016b9108> held68; /* +0x68 */
    u8 unknown70[0x8];
    Pair004066c0 pairs78[5];            /* +0x78 */
    Object0134f620 objectsa0;           /* +0xa0 */
    Ref00503fb0<Object016b9108> heldb8; /* +0xb8 */
    Ref00503fb0<Object016b9108> heldc0; /* +0xc0 */
    Ref00503fb0<Object016b9108> heldc8; /* +0xc8 */
    Array05943280<Name> namesd0;        /* +0xd0 */
    u8 unknowne8[0x20];
    Ref00503fb0<Object016b9108> held108; /* +0x108 */
    u8 unknown110[0x14];
    Name name124; /* +0x124 */
    u8 unknown128[0x4];
    Name name12c;                        /* +0x12c */
    Ref00503fb0<Object016b9108> held130; /* +0x130 */
    Ref00503fb0<Object016b9108> held138; /* +0x138 */
    Name name140;                        /* +0x140 */
    u8 unknown144[0xc4];
    Ref00503fb0<Object016b9108> held208; /* +0x208 */
    u8 unknown210[0x10];
};

#endif
