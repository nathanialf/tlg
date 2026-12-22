/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_event00a104a0.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: the table of eleven event handlers at 0x5826b70, each a
 * name made from a string and the function called for it. FUN_00a104a0, this
 * file's static initializer, builds the vector constants of
 * tlg_game_vector.h (config/header_statics.base.txt) and two names, fills
 * the table and registers FUN_00a117f0, the array's destructor, which drops
 * the eleven names from the last to the first.
 * FUN_00a092d0 reads the table. */
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5826d50(D_15cb5dd, false);
Name D_5826d54(D_15cb5e6, false);

extern const char D_15a31fc[32];
extern const char D_15a321c[48];
extern const char D_15a324c[43];
extern const char D_15a3277[34];
extern const char D_15a3299[31];
extern const char D_15a32b8[39];
extern const char D_15a32df[40];
extern const char D_15a3307[37];
extern const char D_15a332c[38];
extern const char D_15a3352[27];
extern const char D_15a336d[27];

void FUN_00a11860(Event00a104a0 *event);
void FUN_00a11ee0(Event00a104a0 *event);
void FUN_00a11f90(Event00a104a0 *event);
void FUN_00a12040(Event00a104a0 *event);
void FUN_00a120e0(Event00a104a0 *event);
void FUN_00a12180(Event00a104a0 *event);
void FUN_00a12270(Event00a104a0 *event);
void FUN_00a12360(Event00a104a0 *event);
void FUN_00a12460(Event00a104a0 *event);
void FUN_00a12560(Event00a104a0 *event);
void FUN_00a12740(Event00a104a0 *event);

typedef void (*Handler00a104a0)(Event00a104a0 *event); /* derived name */

/* a name and the function it stands for, 16 bytes */
struct Entry00a104a0 {       /* derived name */
    Name name;               /* +0x0 */
    Handler00a104a0 handler; /* +0x8 */
};

static Entry00a104a0 D_5826b70[] = {
    {Name(D_15a31fc), FUN_00a11860}, {Name(D_15a321c), FUN_00a11ee0},
    {Name(D_15a324c), FUN_00a11f90}, {Name(D_15a3277), FUN_00a12040},
    {Name(D_15a3299), FUN_00a120e0}, {Name(D_15a32b8), FUN_00a12180},
    {Name(D_15a32df), FUN_00a12270}, {Name(D_15a3307), FUN_00a12360},
    {Name(D_15a332c), FUN_00a12460}, {Name(D_15a3352), FUN_00a12560},
    {Name(D_15a336d), FUN_00a12740},
};
