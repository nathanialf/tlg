/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016bdc60.h"
#include "tlg_game_playgo00d006b0.h"

// NONMATCHING: FUN_00e5f590 13/95, size equal (384): the base reloads the buffer's length for the mount only in the heap arm (after slot 4) and passes the size itself in the zero and malloc arms (a load PRE'd into one predecessor), and places the malloc arm before the join; this build loads the length once at the join and puts the malloc arm above the loop's header.
/* derived names: slot 29 of the vtable at 0x16bdc60: each archive that is
 * enabled and mountable and not tried yet, once the world's content chunk
 * it lives in is present, gets a mount buffer of the size Fios asks for
 * (from the thread's heap, 32-byte aligned) in its slot and is mounted at
 * the mount point; it is marked tried whether the size was given or not. */
void Object016bdc60::FUN_00e5f590()
{
    for (int i = 0; i < 7; ++i) {
        Archive0179ed60 &archive = D_179ed60[i];
        if (!archive.enabled || !archive.mountable || archive.mounted)
            continue;
        if (!D_5938c40->chunks->loci[archive.chunk])
            continue;
        const int slot = archive.slot;
        const SceFiosSize size = sceFiosArchiveGetMountBufferSizeSync(0, archive.path, 0);
        if (size >= 0) {
            buffers[slot].length = size;
            buffers[slot].pointer = allocateBlock(size, 0x20);
            sceFiosArchiveMountSync(0, &archives[slot], archive.path, mountPoint, buffers[slot], 0);
        }
        archive.mounted = true;
    }
}
