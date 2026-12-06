/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_name.h"
#include "tlg_libc.h"

extern "C" {
/* the import's name is its NID's (config/imports.base.txt); the parameters
 * are read from this call: a flag (0 here), the path, the buffer the
 * resolved path is written to and the buffer's size */
int sceFiosOverlayResolveSync(int resolveFlag, const char *inPath, char *outPath, size_t maxPath);
}

/* derived names: a virtual function (its pointer at 0x16c1d50; the object
 * is not read): a path's name resolved through the file system's overlays
 * (sceFiosOverlayResolveSync into 0x400 bytes): the name of the resolved
 * path, the empty name when that is empty, and the path's own name when the
 * resolution fails. The result's index is stored once, on every path (`mov
 * [r14], ebx` at 0xe5fac9), so the name is made once from an index whose
 * reference is taken already: intern()'s, or the path's own with its count
 * raised as a copy raises it (retained; the copy constructor in one arm
 * stores through an address of its own and leaves two stores). */
static inline unsigned retained(const Name &name) /* derived name */
{
    __sync_fetch_and_add(&D_17ac870[name.index].references10, 1);
    return name.index;
}

Name FUN_00e5fa30(void *, const Name &path) /* derived name */
{
    char resolved[0x400];
    return Name(sceFiosOverlayResolveSync(0, path.string(), resolved, sizeof(resolved)) != 0
                    ? retained(path)
                    : Name::intern(resolved));
}
