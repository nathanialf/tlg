/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_name.h"

/* derived names: FUN_008506c0 (6337 bytes) is this unit's static
 * initializer: after the header's vectors it builds a table of fifty
 * entries at 0x581d1e0, each a name (the FUN_013bad90 hash of a string,
 * then FUN_013baad0, stored at +0x0) and the address of the function that
 * handles it (stored at +0x8; 0x851284 to 0x851322 the last four), and
 * registers the table's destructor (FUN_00851f90, `lea rdi` at 0x851329)
 * with __cxa_atexit. FUN_001db8b0 and FUN_001f4f10 read the table. The
 * handlers' parameters are not traced. */
struct Handler008506c0; /* derived name: what a handler is given; not traced */

struct Command008506c0 { /* derived name */
    Name name;           /* +0x0 */
    u8 unknown4[0x4];
    int (*handler)(Handler008506c0 *); /* +0x8 */
};

// NONMATCHING: the entries (fifty names and handlers) are not written: the initializer is a draft
// and only the table's destructor (FUN_00851f90, __cxx_global_array_dtor) is claimed
static Command008506c0 D_581d1e0[50];
