/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record FUN_00712f40 and FUN_01362e30 destroy (their
 * bodies not traced): three counted references from +0x8, a name and a
 * fourth reference at the end; the rest not traced */
struct Record01365a60 /* derived name */
{
    ~Record01365a60();

    u8 unknown0[0x8];
    Ref00503fb0<Object016b9108> held8;  /* +0x8 */
    Ref00503fb0<Object016b9108> held10; /* +0x10 */
    Ref00503fb0<Object016b9108> held18; /* +0x18 */
    u8 unknown20[0xe8];
    Name name108;                        /* +0x108 */
    Ref00503fb0<Object016b9108> held110; /* +0x110 */
};

/* derived name: the members destroyed, last first */
Record01365a60::~Record01365a60() {}
