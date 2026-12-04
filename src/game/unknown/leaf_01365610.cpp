/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record FUN_00712f40 and FUN_01362e30 destroy (their
 * bodies not traced): four names and two counted references; the rest not
 * traced */
struct Record01365610 /* derived name */
{
    ~Record01365610();

    u8 unknown0[0x64];
    Name name64; /* +0x64 */
    u8 unknown68[0xc];
    Name name74;                        /* +0x74 */
    Name name78;                        /* +0x78 */
    Name name7c;                        /* +0x7c */
    Ref00503fb0<Object016b9108> held80; /* +0x80 */
    Ref00503fb0<Object016b9108> held88; /* +0x88 */
};

/* derived name: the members destroyed, last first */
Record01365610::~Record01365610() {}
