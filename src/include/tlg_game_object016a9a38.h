/* src/include/tlg_game_object016a9a38.h: the class whose vtable is at 0x16a9a38
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9A38_H
#define TLG_GAME_OBJECT016A9A38_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00abc3b0.h"
#include "tlg_game_object00abf490.h"
#include "tlg_game_object016a9990.h"
#include "tlg_game_object016b9108.h"

/* derived names: objects of no traced type kept at +0x380 and +0x388 of
 * Object016a9a38, freed by its destructor with operator delete alone */
struct Part016a9a38_380 { /* derived name */
};

struct Part016a9a38_388 { /* derived name */
};

/* derived names: an element of the array at +0x1820 of Object016a9a38, 0x30
 * bytes (`lea rsi, [rcx+rcx*2]; shl rsi, 4`), its name at +0x4 released
 * by the array's teardown; the rest is not traced */
struct Entry016a9a38_1820 { /* derived name */
    u32 unknown0;
    Name name4; /* +0x4 */
    u8 unknown8[0x28];
};

/* derived names: the class whose vtable is at 0x16a9a38
 * (config/vtables.derived.base.txt, stored by FUN_0042dd90 FUN_0042e5e0), 0x1840 bytes
 * (`mov edi, 0x1840` before operator new in its creator FUN_0042dc30),
 * derived from Object016a9990 (its complete destructor FUN_0042e5e0 ends
 * `jmp 0x42ca10`). The destructor's body empties five references by
 * exchange and deletes the four objects at +0x370 to +0x388; the members are
 * then released, the last first. The fields are traced from that
 * destructor; the rest is not traced. FUN_0042f930, slot 1, is the
 * deleting destructor. */
class Object016a9a38 : public Object016a9990 /* derived name */
{
  public:
    Object016a9a38(const Name &name); /* FUN_0042dd90 */
    virtual ~Object016a9a38();

  private:
    u8 unknown110[0x118];
    Ref00503fb0<Object016b9108> reference228; /* +0x228 */
    u8 unknown230[0x110];
    Ref00503fb0<Object016b9108> reference340; /* +0x340 */
    Ref00503fb0<Object016b9108> reference348; /* +0x348 */
    Ref00503fb0<Object016b9108> reference350; /* +0x350 */
    Ref00503fb0<Object016b9108> reference358; /* +0x358 */
    Ref00503fb0<Object016b9108> reference360; /* +0x360 */
    u8 unknown368[0x8];
    Object00abf490 *object370;                /* +0x370 */
    Object00abc3b0 *object378;                /* +0x378 */
    Part016a9a38_380 *object380;              /* +0x380 */
    Part016a9a38_388 *object388;              /* +0x388 */
    Ref00503fb0<Object016b9108> reference390; /* +0x390 */
    Name name398;                             /* +0x398 */
    Name name39c;                             /* +0x39c */
    u8 unknown3a0[0x10];
    Name name3b0; /* +0x3b0 */
    u8 unknown3b4[0x14];
    Ref00503fb0<Object016b9108> reference3c8; /* +0x3c8 */
    u8 unknown3d0[0x14];
    Name name3e4; /* +0x3e4 */
    Name name3e8; /* +0x3e8 */
    u8 unknown3ec[0x14];
    OwnedBlock05943280 block400; /* +0x400 */
    u8 unknown408[0x10];
    Array05943280<Name> names418; /* +0x418 */
    u8 unknown430[0x8];
    Ref00503fb0<Object016b9108> reference438; /* +0x438 */
    OwnedBlock05943280 block440;              /* +0x440 */
    u8 unknown448[0x118];
    Name name560; /* +0x560 */
    Name name564; /* +0x564 */
    u8 unknown568[0x438];
    Ref00503fb0<Object016b9108> reference9a0; /* +0x9a0 */
    Ref00503fb0<Object016b9108> reference9a8; /* +0x9a8 */
    OwnedBlock05943280 block9b0;              /* +0x9b0 */
    u8 unknown9b8[0x10];
    Name name9c8; /* +0x9c8 */
    u8 unknown9cc[0x3c];
    Name namea08; /* +0xa08 */
    u8 unknowna0c[0x6c];
    Name namea78; /* +0xa78 */
    u8 unknowna7c[0x2e4];
    Ref00503fb0<Object016b9108> referenced60; /* +0xd60 */
    u8 unknownd68[0xc];
    Name named74; /* +0xd74 */
    u8 unknownd78[0x888];
    Ref00503fb0<Object016b9108> reference1600; /* +0x1600 */
    Name name1608;                             /* +0x1608 */
    Name name160c;                             /* +0x160c */
    u8 unknown1610[0x1d4];
    Name name17e4; /* +0x17e4 */
    Name name17e8; /* +0x17e8 */
    u8 unknown17ec[0x4];
    OwnedBlock05943280 block17f0; /* +0x17f0 */
    u8 unknown17f8[0x28];
    Array05943280<Entry016a9a38_1820> entries1820; /* +0x1820 */
    u8 unknown1838[0x8];
};

#endif
