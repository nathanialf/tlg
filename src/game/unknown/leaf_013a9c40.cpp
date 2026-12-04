/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record FUN_00c67250 and FUN_00d392f0 destroy (their
 * bodies not traced): three arrays of values with no destructor (their
 * elements not traced), two counted references and a name */
struct Record013a9c40 /* derived name */
{
    ~Record013a9c40();

    Array05943280<u32> unknown0;        /* +0x0 */
    Array05943280<u32> unknown18;       /* +0x18 */
    Array05943280<u32> unknown30;       /* +0x30 */
    Ref00503fb0<Object016b9108> held48; /* +0x48 */
    Ref00503fb0<Object016b9108> held50; /* +0x50 */
    u8 unknown58[0x28];
    Name name80; /* +0x80 */
};

/* derived name: the members destroyed, last first */
Record013a9c40::~Record013a9c40() {}
