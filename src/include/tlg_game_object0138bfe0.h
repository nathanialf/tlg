/* src/include/tlg_game_object0138bfe0.h: the 0x58-byte element of the array
 * at +0x38 of Object016b1c50 (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT0138BFE0_H
#define TLG_GAME_OBJECT0138BFE0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: destroyed by FUN_0138bfe0 (leaf_0138bfe0.cpp), which the
 * array's destructor calls for each one (0xa27e30: `mov eax, ebx; imul rdi,
 * rax, 0x58; add rdi, [r15+0x38]; call 0x138bfe0`: the row named as its
 * destructor, D15): two counted references at +0x48 and +0x50 and thirteen
 * names from +0x0, released last first. The words at +0x4, +0xc, +0x38 and
 * the eight bytes at +0x40 are not traced. */
class Object0138bfe0 /* derived name */
{
  public:
    ~Object0138bfe0();

  private:
    Name name0; /* +0x0 */
    u8 unknown4[0x4];
    Name name8; /* +0x8 */
    u8 unknownc[0x4];
    Name name10; /* +0x10 */
    Name name14; /* +0x14 */
    Name name18; /* +0x18 */
    Name name1c; /* +0x1c */
    Name name20; /* +0x20 */
    Name name24; /* +0x24 */
    Name name28; /* +0x28 */
    Name name2c; /* +0x2c */
    Name name30; /* +0x30 */
    Name name34; /* +0x34 */
    u8 unknown38[0x4];
    Name name3c; /* +0x3c */
    u8 unknown40[0x8];
    Ref00503fb0<Object016b9108> held48; /* +0x48 */
    Ref00503fb0<Object016b9108> held50; /* +0x50 */
};

#endif
