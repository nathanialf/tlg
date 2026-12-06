/* src/include/tlg_game_gamecamera.h: GameCamera, the class whose vtable is
 * at 0x16abfe8 (game region; docs/TARGETS.md). The class name is a fact (the
 * string below); every other name here is derived. */
#ifndef TLG_GAME_GAMECAMERA_H
#define TLG_GAME_GAMECAMERA_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_table01352a50.h"

/* derived names: the classes of the objects the arrays at +0x2190, +0x21a8
 * and +0x21d0 of GameCamera hold, over the root (not traced): the
 * destructor tears the three arrays down in line, each an instantiation of
 * its own, where the arrays of references to the root call theirs
 * (0x134f620) */
class Item016abfe8_2190 : public Object016b9108 /* derived name */
{
};

class Item016abfe8_21a8 : public Object016b9108 /* derived name */
{
};

class Item016abfe8_21d0 : public Object016b9108 /* derived name */
{
};

/* GameCamera: the class whose vtable is at 0x16abfe8
 * (config/vtables.derived.base.txt, stored by FUN_006339a0 FUN_00634720),
 * derived from Object016c7d08 (its complete destructor FUN_00634720 ends
 * `jmp 0xafd410`). Its name is the destructor's: it logs
 * "GameCamera(%s)::Term\n" (the string at 0x158aad5) with the object's
 * name. The member names are derived. The fields are traced where that destructor tears them
 * down, the last first, after FUN_00635fb0 and the log; the rest is not
 * traced. FUN_006355f0, slot 1, is the deleting destructor. */
class GameCamera : public Object016c7d08
{
  public:
    virtual ~GameCamera();

    /* FUN_00635fb0: the camera's component taken out of the cameras'
     * node, seven references emptied, the buckets cleared */
    void FUN_00635fb0();

  private:
    Ref00503fb0<Object016b9108> reference60; /* +0x60 */
    Name name68;                             /* +0x68 */
    Name name6c;                             /* +0x6c */
    Name name70;                             /* +0x70 */
    Name name74;                             /* +0x74 */
    Ref00503fb0<Object016b9108> reference78; /* +0x78 */
    Ref00503fb0<Object016b9108> reference80; /* +0x80 */
    Ref00503fb0<Object016b9108> reference88; /* +0x88 */
    Ref00503fb0<Object016b9108> reference90; /* +0x90 */
    Ref00503fb0<Object016b9108> reference98; /* +0x98 */
    Ref00503fb0<Object016b9108> referencea0; /* +0xa0 */
    Ref00503fb0<Object016b9108> referencea8; /* +0xa8 */
    u8 unknownb0[0x8];
    Table01352a50<1024> tableb8; /* +0xb8 */
    u8 unknown20d8[0x98];
    Ref00503fb0<Object016b9108> reference2170;               /* +0x2170 */
    Name name2178;                                           /* +0x2178 */
    Name name217c;                                           /* +0x217c */
    Name name2180;                                           /* +0x2180 */
    Ref00503fb0<Object016b9108> reference2188;               /* +0x2188 */
    Array05943280<Ref00503fb0<Item016abfe8_2190>> items2190; /* +0x2190 */
    Array05943280<Ref00503fb0<Item016abfe8_21a8>> items21a8; /* +0x21a8 */
    u8 unknown21c0[0x8];
    Name name21c8; /* +0x21c8 */
    u8 unknown21cc[0x4];
    Array05943280<Ref00503fb0<Item016abfe8_21d0>> items21d0; /* +0x21d0 */
    Name name21e8;                                           /* +0x21e8 */
    u8 unknown21ec[0x4];
    Ref00503fb0<Object016b9108> reference21f0; /* +0x21f0 */
    u8 unknown21f8[0xe8];
    Ref00503fb0<Object016b9108> reference22e0; /* +0x22e0 */
    u8 unknown22e8[0x468];
    Ref00503fb0<Object016b9108> reference2750; /* +0x2750 */
    u8 unknown2758[0x8];
    Ref00503fb0<Object016b9108> reference2760; /* +0x2760 */
    u8 unknown2768[0x8];
    Ref00503fb0<Object016b9108> reference2770; /* +0x2770 */
    u8 unknown2778[0x1a8];
    Ref00503fb0<Object016b9108> reference2920; /* +0x2920 */
    u8 unknown2928[0x160];
    Array05943280<u32> values2a88; /* +0x2a88 */
    u8 unknown2aa0[0x740];
    Object016cb318 objects31e0[15]; /* +0x31e0 */
    Name name4ef0;                  /* +0x4ef0 */
    u8 unknown4ef4[0x24];
    Array05943280<u32> values4f18; /* +0x4f18 */
};

#endif
