/* src/include/tlg_game_soundsource.h: one of the sound source entities the
 * executable registers (FUN_00a31aa0 0xa3b9f9: SoundSourceElement, 0x260
 * bytes, parent Entity; the liner that holds them is
 * tlg_game_soundsourceliner.h's). The class name and the named fields are the
 * registration's; the rest are derived names. */
#ifndef TLG_GAME_SOUNDSOURCE_H
#define TLG_GAME_SOUNDSOURCE_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

class SoundSourceElement : public Object016b85e0
{
  public:
    u8 unknown238[0x240 - 0x238];
    Name refEntityName; /* +0x240 */
    Name volumeName;    /* +0x244 */
    u8 unknown248[0x8];
    Float4A velocity; /* +0x250 */
};

static_assert(offsetof(SoundSourceElement, refEntityName) == 0x240 &&
                  offsetof(SoundSourceElement, velocity) == 0x250 &&
                  sizeof(SoundSourceElement) == 0x260,
              "SoundSourceElement");
/* derived names: gives the element's refEntityName the name of the entity
 * it is handed, or releases it when it is handed none */
void FUN_00b4d190(SoundSourceElement *self, const Object016b9108 *object);

#endif
