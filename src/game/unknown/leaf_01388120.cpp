/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record FUN_009f8e00, FUN_009f9c50 and FUN_009fa9f0
 * destroy (their bodies not traced): five counted references, one at +0xa8
 * and four from +0xc0; the rest not traced */
struct Record01388120 /* derived name */
{
    ~Record01388120();

    u8 unknown0[0xa8];
    Ref00503fb0<Object016b9108> helda8; /* +0xa8 */
    u8 unknownb0[0x10];
    Ref00503fb0<Object016b9108> heldc0; /* +0xc0 */
    Ref00503fb0<Object016b9108> heldc8; /* +0xc8 */
    Ref00503fb0<Object016b9108> heldd0; /* +0xd0 */
    Ref00503fb0<Object016b9108> heldd8; /* +0xd8 */
};

/* derived name: the members destroyed, last first */
Record01388120::~Record01388120() {}
