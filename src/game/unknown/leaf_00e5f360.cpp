/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sce_fios.h"
#include "tlg_types.h"

/* derived names: the language the game runs in: its index (+0x4, 0 for
 * none) and its code (+0x8), as a file name's part */
struct Language05938c40 { /* derived name */
    u8 unknown0[0x4];
    int index;        /* +0x4 */
    const char *code; /* +0x8 */
};

/* derived names: the game's object, seen from here: its language at +0xf70 */
struct Object05938c40 { /* derived name */
    u8 unknown0[0xf70];
    Language05938c40 *language; /* +0xf70 */
};

extern Object05938c40 *D_5938c40;

/* derived names: an archive the game mounts: its path, made from the
 * directory and the archive's name, and whether it is used */
struct Archive00e5f360 { /* derived name */
    char path[0x3e];
    u8 unknown3e[0x2];
    bool unknown40; /* +0x40 */
    bool used;      /* +0x41 */
};

/* derived names: the game's archives (each 16-byte aligned in the base,
 * with the language archive's two words between the first two); read by
 * FUN_00e5c990 and the mounting, so not this file's alone */
Archive00e5f360 D_179ed6c; /* derived name: trico_boot */
bool D_179edb4;            /* derived name: whether the language archive is used */
int D_179edb8;             /* derived name: the language archive's index, -1 for none */
Archive00e5f360 D_179edbc; /* derived name: the language's */
Archive00e5f360 D_179ee0c; /* derived name: trico_001 */
Archive00e5f360 D_179ee5c; /* derived name: trico_002 */
Archive00e5f360 D_179eeac; /* derived name: trico_003 */
Archive00e5f360 D_179eefc; /* derived name: trico_other */
Archive00e5f360 D_179ef4c; /* derived name: not set here */

extern const char D_15bfdb2[17]; /* "trico_boot.psarc" */
extern const char D_15bfdc3[17]; /* "%strico_%s.psarc" */
extern const char D_15bfdd4[16]; /* "trico_001.psarc" */
extern const char D_15bfde4[16]; /* "trico_002.psarc" */
extern const char D_15bfdf4[16]; /* "trico_003.psarc" */
extern const char D_15bfe04[18]; /* "trico_other.psarc" */

/* derived name: the archives' paths made from the directory given: every
 * archive cleared, then, for a directory, the boot archive, the language's
 * when the game has a language (its index the language's plus one, 2 for
 * language 23), the three numbered ones and the other, which is used when
 * its file exists */
// NONMATCHING: single-unit 90/106, size equal (558), two compiles (round 1144B): every instruction is the
// base's but the order of the clearing stores: the base clears archive by archive (`+0x20`, `+0x0`, the word at
// +0x40), the build all 32-byte stores first, then the seven words; and `mov rbx, rdi` after the zero vector
// here. With the archives static the clearing of the unread ones (and the two words) was dropped
void FUN_00e5f360(const char *directory) /* derived name */
{
    D_179ed6c = Archive00e5f360();
    D_179edbc = Archive00e5f360();
    D_179ee0c = Archive00e5f360();
    D_179ee5c = Archive00e5f360();
    D_179eeac = Archive00e5f360();
    D_179eefc = Archive00e5f360();
    D_179ef4c = Archive00e5f360();
    if (!directory)
        return;
    snprintf(D_179ed6c.path, sizeof(D_179ed6c.path), "%s%s", directory, D_15bfdb2);
    D_179ed6c.used = true;
    D_179edbc.used = false;
    D_179edb4 = false;
    D_179edb8 = -1;
    if (D_5938c40->language->index != 0) {
        snprintf(D_179edbc.path, sizeof(D_179edbc.path), D_15bfdc3, directory,
                 D_5938c40->language->code);
        const int index = D_5938c40->language->index;
        D_179edb8 = index == 23 ? 2 : index + 1;
        D_179edbc.used = true;
        D_179edb4 = true;
    }
    snprintf(D_179ee0c.path, sizeof(D_179ee0c.path), "%s%s", directory, D_15bfdd4);
    D_179ee0c.used = true;
    snprintf(D_179ee5c.path, sizeof(D_179ee5c.path), "%s%s", directory, D_15bfde4);
    D_179ee5c.used = true;
    snprintf(D_179eeac.path, sizeof(D_179eeac.path), "%s%s", directory, D_15bfdf4);
    D_179eeac.used = true;
    snprintf(D_179eefc.path, sizeof(D_179eefc.path), "%s%s", directory, D_15bfe04);
    D_179eefc.used = sceFiosFileExistsSync(0, D_179eefc.path);
}
