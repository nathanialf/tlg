/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_log.h"
#include "tlg_libc.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_propertytext00d48080.h"
#include "tlg_game_words00c90d90.h"

/* derived names: the object and the property a dotted path names
 * (leaf_00cbc910.cpp) */
const void *FUN_00cbc910(const char *path, Property00e78f90 *property, Object016b9108 **found);

/* derived name: a debug command (FUN_013a2ee0's kind: the line cut into its
 * words): "set <property> <value>" sets the property the second word names
 * (FUN_00cbc910) from the rest of the line as it was given, the third word
 * on (FUN_00d48080, FUN_013a6f60 in mode 0), and answers what the setting
 * returns; 0 with fewer than three words, after the usage (the message is a
 * fact), or when no such property is found. */
int FUN_013ae630(void *self, const char *command) /* derived name */
{
    Words00c90d90 line;
    if (command)
        line.split(command);
    if (line.count >= 3) {
        Object016b9108 *found;
        Property00e78f90 property;
        if (FUN_00cbc910(line.items[1], &property, &found)) {
            PropertyText00d48080 text;
            FUN_00d48080(&text, command + int(line.items[2] - line.line), &property);
            return FUN_013a6f60(&property, found, &text, 0);
        }
    } else {
        FUN_00c831d0(self, "set <property> <value>\n");
    }
    return 0;
}
