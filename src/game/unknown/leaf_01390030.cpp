/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record of nine counted references, four from +0x0 and
 * five from +0x28 (no caller calls it directly) */
struct Record01390030 /* derived name */
{
    ~Record01390030();

    Ref00503fb0<Object016b9108> held0;  /* +0x0 */
    Ref00503fb0<Object016b9108> held8;  /* +0x8 */
    Ref00503fb0<Object016b9108> held10; /* +0x10 */
    Ref00503fb0<Object016b9108> held18; /* +0x18 */
    u8 unknown20[0x8];
    Ref00503fb0<Object016b9108> held28; /* +0x28 */
    Ref00503fb0<Object016b9108> held30; /* +0x30 */
    Ref00503fb0<Object016b9108> held38; /* +0x38 */
    Ref00503fb0<Object016b9108> held40; /* +0x40 */
    Ref00503fb0<Object016b9108> held48; /* +0x48 */
};

/* derived name: the references released, last first */
Record01390030::~Record01390030() {}
