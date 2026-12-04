/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record013663d0.h"

/* derived names: a record FUN_00712f40 and FUN_01362e30 destroy (their
 * bodies not traced): counted references and names, an array of values
 * with no destructor at +0xa8 (its elements not traced), three records of
 * 0x70 bytes from +0x3a0, an array of counted references and an array of
 * names at the end; the rest not traced */
struct Record01365f60 /* derived name */
{
    ~Record01365f60();

    u8 unknown0[0x58];
    Ref00503fb0<Object016b9108> held58; /* +0x58 */
    Name name60;                        /* +0x60 */
    u8 unknown64[0x44];
    Array05943280<u32> unknowna8; /* +0xa8 */
    u8 unknownc0[0x70];
    Ref00503fb0<Object016b9108> held130; /* +0x130 */
    Ref00503fb0<Object016b9108> held138; /* +0x138 */
    u8 unknown140[0x80];
    Name name1c0; /* +0x1c0 */
    u8 unknown1c4[0xc];
    Name name1d0; /* +0x1d0 */
    u8 unknown1d4[0x3c];
    Ref00503fb0<Object016b9108> held210; /* +0x210 */
    u8 unknown218[0x138];
    Ref00503fb0<Object016b9108> held350; /* +0x350 */
    u8 unknown358[0x48];
    Record013663d0 record3a0; /* +0x3a0 */
    Record013663d0 record410; /* +0x410 */
    Record013663d0 record480; /* +0x480 */
    u8 unknown4f0[0x48];
    Object0134f620 references538; /* +0x538 */
    Array05943280<Name> names550; /* +0x550 */
};

/* derived name: the members destroyed, last first */
Record01365f60::~Record01365f60() {}
