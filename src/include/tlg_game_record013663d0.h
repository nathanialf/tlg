/* src/include/tlg_game_record013663d0.h: a record with no virtual function
 * whose destructor is a function of its own (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_RECORD013663D0_H
#define TLG_GAME_RECORD013663D0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: a record with no virtual function whose destructor is a
 * function of its own (0x13663d0, leaf_013663d0.cpp, called by FUN_01365f60 for the three
 * at +0x3a0 of Record01365f60): its
 * members released last first (the name at +0x68, the name at +0x64, the reference at +0x58, the reference at +0x50). The other fields are not traced. */
struct Record013663d0 /* derived name */
{
    ~Record013663d0();

    u8 unknown0[0x50];
    Ref00503fb0<Object016b9108> held50; /* +0x50 */
    Ref00503fb0<Object016b9108> held58; /* +0x58 */
    u8 unknown60[0x4];
    Name name64; /* +0x64 */
    Name name68; /* +0x68 */
};

#endif
