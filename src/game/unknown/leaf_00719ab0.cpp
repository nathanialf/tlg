/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived name: slot 7: the base's slot 7 first; then, with +0xc00 set and
 * an object at +0xbf8 and a node at +0x28, the object renamed
 * "<its name>_<the node's name>" unless its name already holds the node's
 * (FUN_00cbc2d0 with the name of the formatted text) */
void Object016ac7c8::FUN_001af750()
{
    Object00ced570::FUN_001af750();
    if (unknownc00 && namedbf8 && unknown28) {
        const char *name = namedbf8->name.string();
        const char *nodeName = static_cast<Object016b9108 *>(unknown28)->name.string();
        if (!strstr(name, nodeName)) {
            String01331840 text;
            FUN_01331840(&text, "%s_%s", name, nodeName);
            FUN_00cbc2d0(D_5945a38, namedbf8, Name(text));
        }
    }
}
