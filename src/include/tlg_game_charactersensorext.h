/* src/include/tlg_game_charactersensorext.h: the component class whose type
 * registers as "CharacterSensorExt" (game region; docs/TARGETS.md). The
 * class name is the registration's string; every other name here is
 * derived. */
#ifndef TLG_GAME_CHARACTERSENSOREXT_H
#define TLG_GAME_CHARACTERSENSOREXT_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* the class of the type D_5814678 points to: FUN_0069d690 registers it
 * (0x6d2a43: the name "CharacterSensorExt", the parent "SensorExt", the
 * size 0x5500). Two arrays, the names at +0x14e0 indexing the one at
 * +0x14c8 */
struct CharacterSensorExt : Object01343880 {
    /* whether the name is one of the names, at an index the other array
     * reaches (0xaba7f2; the same test at 0xaba3d6 and 0xabab1e) */
    bool holds(const Name &name) const /* derived name */
    {
        const int index = names.indexOf(name);
        return index >= 0 && unknown14c8.size() > unsigned(index);
    }

    u8 unknown34[0x1490];
    Array05943280<int> unknown14c8; /* +0x14c8 */
    Array05943280<Name> names;      /* +0x14e0 */
};

extern const Type00503fb0 *D_5814678; /* derived name: CharacterSensorExt's type */

#endif
