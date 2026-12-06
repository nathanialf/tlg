/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_sndxs_file.h"
#include "tlg_types.h"

int FUN_00f19900(int code, const char *function, int line, const char *format, ...);

/* derived name: the open file of a handle with one user more, null when the handle names none
 * (logged for the API function `function`), when the file is closing or not open */
SndxsFile00f199e0 *FUN_00f199e0(u32 handle, const char *function) /* derived name */
{
    const int slot = D_5ace490.slotOf(handle);
    if (slot < 0) {
        if (function)
            FUN_00f19900(-9, function, 292, "sceSndxsFile%s() unknown handle (%d)\n", function,
                         handle);
        return 0;
    }
    SndxsFile00f199e0 *file = &D_5ace490.files[slot];
    if (!file->acquire())
        return 0;
    if (file->handle != handle) {
        file->release();
        return 0;
    }
    if (!file->open) {
        file->release();
        return 0;
    }
    return file;
}
