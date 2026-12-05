/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00368780 is this file's static initializer, func_0033dd10.cpp's
 * twin up to its last object. It builds the vector constants of tlg_game_vector.h
 * into the file's own copies (config/header_statics.base.txt), then 1 name from a
 * string, registered with Name's destructor (0x1331800), then the file's own
 * table of four 0x1c-byte records, each cleared by its constructor (four 32-byte
 * zero stores over 0x70 bytes). FUN_00367eb0 writes record [n] (n below 4) from a
 * script call's result of seven words or more, FUN_00368030 reads the table. */

/* derived name: seven words a script call fills, cleared by the constructor */
struct Record0057cf650 { /* derived name */

    Record0057cf650() : words() {}

    u32 words[7]; /* +0x0 */
};

extern const char D_15ca420[7];

Name D_57cf7f0(D_15ca420, false);
Record0057cf650 D_57cf650[4];
