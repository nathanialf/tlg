/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record of six counted references that FUN_003fd0a0,
 * FUN_004021a0 and FUN_00402fe0 destroy (their bodies not traced) */
struct Record0134f870 /* derived name */
{
    ~Record0134f870();

    Ref00503fb0<Object016b9108> held0;  /* +0x0 */
    Ref00503fb0<Object016b9108> held8;  /* +0x8 */
    Ref00503fb0<Object016b9108> held10; /* +0x10 */
    Ref00503fb0<Object016b9108> held18; /* +0x18 */
    Ref00503fb0<Object016b9108> held20; /* +0x20 */
    Ref00503fb0<Object016b9108> held28; /* +0x28 */
};

/* derived name: the references released, last first */
Record0134f870::~Record0134f870() {}
