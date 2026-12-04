/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the 0x40-byte element of the array at +0x80 below: an
 * array of values with no destructor and a name at +0x34; the rest not
 * traced */
struct Entry0134e060 /* derived name */
{
    Array05943280<u32> unknown0; /* +0x0 */
    u8 unknown18[0x1c];
    Name name34; /* +0x34 */
    u8 unknown38[0x8];
};

/* derived names: a record FUN_0037e960 and FUN_003806f0 destroy (their
 * bodies not traced): an array of values with no destructor at +0x38,
 * three counted references and the array of entries above; the words
 * before +0x38 not traced */
struct Record0134e060 /* derived name */
{
    ~Record0134e060();

    u8 unknown0[0x38];
    Array05943280<u32> unknown38; /* +0x38 */
    u8 unknown50[0x10];
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
    Ref00503fb0<Object016b9108> held68; /* +0x68 */
    Ref00503fb0<Object016b9108> held70; /* +0x70 */
    u8 unknown78[0x8];
    Array05943280<Entry0134e060> entries80; /* +0x80 */
};

// NONMATCHING: 194/203: the element loop loads the block into rdx and the name's index into ecx in the base, the
// other way round in the build (register assignment only).
/* derived name: the members destroyed, last first */
Record0134e060::~Record0134e060() {}
