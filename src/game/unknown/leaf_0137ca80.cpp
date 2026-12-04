/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record of nine counted references from +0x8 that
 * FUN_00950760, FUN_00cc7440 and FUN_0137d2b0 destroy (their bodies not
 * traced); the word at +0x0 not traced */
struct Record0137ca80 /* derived name */
{
    ~Record0137ca80();

    u8 unknown0[0x8];
    Ref00503fb0<Object016b9108> held8;  /* +0x8 */
    Ref00503fb0<Object016b9108> held10; /* +0x10 */
    Ref00503fb0<Object016b9108> held18; /* +0x18 */
    Ref00503fb0<Object016b9108> held20; /* +0x20 */
    Ref00503fb0<Object016b9108> held28; /* +0x28 */
    Ref00503fb0<Object016b9108> held30; /* +0x30 */
    Ref00503fb0<Object016b9108> held38; /* +0x38 */
    Ref00503fb0<Object016b9108> held40; /* +0x40 */
    Ref00503fb0<Object016b9108> held48; /* +0x48 */
};

/* derived name: the references released, last first */
Record0137ca80::~Record0137ca80() {}
