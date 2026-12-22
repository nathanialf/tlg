/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00ad90c0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then two names from strings, each
 * registered with Name's destructor (0x1331800), and two tables of debug
 * watches of the possession flag, the first of two entries, the second of
 * one: the data segment holds each table's address and count (0x17ac700,
 * 0x17ac710); no code names them. */
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_582d650(D_15cb5dd, false);
Name D_582d654(D_15cb5e6, false);

/* derived names: a watched value, 0x70 bytes: a field of the object by its
 * offset or a named value, where its text is drawn (a point and a rotation,
 * copied lane by lane from the header's vector) and the text's label, which
 * gives the value's type ("(S32)", "(Bool)") */
struct Watch0582d660 { /* derived name */
    int unknown0;      /* +0x0 */
    int kind;          /* +0x4 */
    int unknown8;      /* +0x8 */
    u64 unknown10;     /* +0x10: no pointer: stored apart from the name (0xad929a) */
    const char *name;  /* +0x18 */
    int offset;        /* +0x20 */
    Float4A position;  /* +0x30 */
    Float4A rotation;  /* +0x40 */
    int unknown50;     /* +0x50 */
    int unknown54;     /* +0x54 */
    int unknown58;     /* +0x58 */
    const char *label; /* +0x60 */
};

extern const char D_15ca3f0[24];
extern const char D_15a8f02[44];
extern const char D_15a8f2e[16];
extern const char D_15a8f3e[28];

Watch0582d660 D_582d660[2] = {{0, 3, 1, 0, D_15ca3f0, 0, Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                               Float4A(VECTOR_W), 0, 0, 0, D_15a8f02},
                              {0, 4, 0, 0, D_15a8f2e, 0x188, Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                               Float4A(VECTOR_W), 0, 0, 1, D_15a8f3e}};

Watch0582d660 D_582d740[1] = {{0, 4, 0, 0, D_15a8f2e, 0x188, Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                               Float4A(VECTOR_W), 0, 0, 0, D_15a8f3e}};
