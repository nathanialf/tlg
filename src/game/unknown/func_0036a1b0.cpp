/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016a8b58.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0036a1b0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt). Then, in declaration order, 2 lists,
 * each destroyed by the array destructor the compiler writes for it
 * (0x36ab40, 0x36abb0). What reads them is not traced. */

extern const char D_1566660[13];
extern const char D_156a424[11];
extern const char D_156a42f[11];
extern const char D_156a43a[11];
extern const char D_156a445[11];
extern const char D_156a450[11];
extern const char D_156a45b[11];
extern const char D_156a466[11];
extern const char D_156a471[11];
extern const char D_156a47c[11];
extern const char D_156a487[11];
extern const char D_156a492[11];
extern const char D_156a49d[11];
extern const char D_156a4a8[11];
extern const char D_156a4b3[11];
extern const char D_156a4be[11];
extern const char D_156a4c9[11];
extern const char D_156a4d4[11];
extern const char D_156a4df[11];
extern const char D_156a4ea[11];
extern const char D_156a4f5[11];
extern const char D_156a500[11];
extern const char D_156a50b[11];
extern const char D_156a516[11];
extern const char D_156a521[12];
extern const char D_15cb0f3[13];
extern const char D_15cb100[11];
extern const char D_15cb10b[11];
extern const char D_15cb116[11];
extern const char D_15cb121[11];
extern const char D_15cb12c[11];
extern const char D_15cb137[11];
extern const char D_15cb142[11];
extern const char D_15cb14d[11];
extern const char D_15cb158[11];
extern const char D_15cb163[11];
extern const char D_15cb16e[11];
extern const char D_15cb179[11];
extern const char D_15cb184[11];
extern const char D_15cb18f[11];
extern const char D_15cb19a[11];
extern const char D_15cb1a5[11];
extern const char D_15cb1b0[11];
extern const char D_15cb1bb[11];
extern const char D_15cb1c6[11];
extern const char D_15cb1d1[11];
extern const char D_15cb1dc[11];
extern const char D_15cb1e7[11];
extern const char D_15cb1f2[11];
extern const char D_15cb1fd[12];
extern const char D_15cb209[13];

static Name D_57cf800[] = {Name(D_15cb0f3), Name(D_15cb100), Name(D_15cb10b), Name(D_15cb116),
                           Name(D_15cb121), Name(D_15cb12c), Name(D_15cb137), Name(D_15cb142),
                           Name(D_15cb14d), Name(D_15cb158), Name(D_15cb163), Name(D_15cb16e),
                           Name(D_15cb179), Name(D_15cb184), Name(D_15cb18f), Name(D_15cb19a),
                           Name(D_15cb1a5), Name(D_15cb1b0), Name(D_15cb1bb), Name(D_15cb1c6),
                           Name(D_15cb1d1), Name(D_15cb1dc), Name(D_15cb1e7), Name(D_15cb1f2),
                           Name(D_15cb1fd), Name(D_15cb209)};

static Name D_57cf870[] = {
    Name(D_1566660), Name(D_156a424), Name(D_156a42f), Name(D_156a43a), Name(D_156a445),
    Name(D_156a450), Name(D_156a45b), Name(D_156a466), Name(D_156a471), Name(D_156a47c),
    Name(D_156a487), Name(D_156a492), Name(D_156a49d), Name(D_156a4a8), Name(D_156a4b3),
    Name(D_156a4be), Name(D_156a4c9), Name(D_156a4d4), Name(D_156a4df), Name(D_156a4ea),
    Name(D_156a4f5), Name(D_156a500), Name(D_156a50b), Name(D_156a516), Name(D_156a521)};

/* derived name: FUN_00368a80, the constructor (here with the two lists it
 * reads): the root's, 2 at +0x24, the first Name the last of the first
 * list and the second the last of the second, then each array emptied to
 * room for its list and the list's Names added in order (FUN_01344d90,
 * FUN_01344a20; the last add tail-called) */
Object016a8b58::Object016a8b58(const Name &name)
    : Object016b9108(name), unknown24(2), name28(D_57cf800[25]), name48(D_57cf870[24])
{
    const unsigned count30 = sizeof(D_57cf800) / sizeof(D_57cf800[0]);
    names30.clear(count30);
    for (unsigned i = 0; i < count30; ++i)
        names30.add(D_57cf800[i]);
    const unsigned count50 = sizeof(D_57cf870) / sizeof(D_57cf870[0]);
    names50.clear(count50);
    for (unsigned i = 0; i < count50; ++i)
        names50.add(D_57cf870[i]);
}
