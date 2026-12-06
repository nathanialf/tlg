/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bdc60.h"

extern "C" {
/* the imports' names are their NIDs' (config/imports.base.txt); the
 * parameters are read from this function: the overlay's record and the
 * identifier written back, and the identifier removed */
struct FiosOverlay00e5f730; /* derived name */
int sceFiosOverlayAdd(const FiosOverlay00e5f730 *overlay, int *id);
int sceFiosOverlayRemove(int id);
}

/* derived names: the record of an overlay (0x258 bytes, cleared first):
 * its type and order bytes, then the path laid over and the path laid on it */
struct FiosOverlay00e5f730 { /* derived name */
    u8 type;                 /* +0x0 */
    u8 order;                /* +0x1 */
    u8 unknown2[0xe];
    char destination[0x124]; /* +0x10 */
    char source[0x124];      /* +0x134 */
};

/* derived name: a path lower-cased up to its end or its buffer's last byte */
static inline void lowerPath(char *path, int size)
{
    for (int i = 0; i < size - 1; ++i) {
        if (!path[i])
            break;
        path[i] = tolower(path[i]);
    }
}

/* derived names: slot 28 of the vtable at 0x16bdc60: the overlay of the
 * last variant removed, then for a variant that is not the empty name the
 * game directory under the file system's directory overlaid by the
 * variant's ("game_" and the variant's name), its two paths kept lower-cased,
 * and the overlay and the variant kept when Fios adds it */
// NONMATCHING: 763 of 763 bytes, every instruction but the registers of two
// addresses (round 990D, one compile): the base keeps the name table's
// address in r13 from the second snprintf and loads "data_trico" afresh for
// each (`lea r8`), the build keeps "data_trico" in r13 from the first and
// loads the table afresh. Lead: Greedy assigns single-block ranges in
// instruction order, so the base's literal is not one value live from the
// first call (four values, or the first call in a block of its own).
void Object016bdc60::FUN_00e5f730(const Name &variant)
{
    if (overlayA0) {
        sceFiosOverlayRemove(overlayA0);
        overlayA0 = 0;
        nameA4 = Name();
    }
    memset(variantDirectory, 0, sizeof(variantDirectory));
    memset(gameDirectory, 0, sizeof(gameDirectory));
    if (variant.index == 0)
        return;
    FiosOverlay00e5f730 overlay;
    memset(&overlay, 0, sizeof(overlay));
    overlay.type = 1;
    overlay.order = 1;
    snprintf(overlay.destination, sizeof(overlay.destination) - 2, "%s%s/game", directory,
             "data_trico");
    snprintf(overlay.source, sizeof(overlay.source) - 2, "%s%s/game_%s", directory, "data_trico",
             variant.string());
    snprintf(gameDirectory, sizeof(gameDirectory) - 2, "%s%s/game/", directory, "data_trico");
    snprintf(variantDirectory, sizeof(variantDirectory) - 2, "%s%s/game_%s/", directory,
             "data_trico", variant.string());
    lowerPath(variantDirectory, sizeof(variantDirectory));
    lowerPath(gameDirectory, sizeof(gameDirectory));
    int id;
    if (sceFiosOverlayAdd(&overlay, &id) == 0) {
        overlayA0 = id;
        nameA4 = variant;
    }
}
