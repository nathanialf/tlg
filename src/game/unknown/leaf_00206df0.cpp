/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_object016a7650.h"
#include "tlg_game_section013398d0.h"

extern template void Array05943280<Box013398d0>::push(const Box013398d0 &);

/* derived name: while the section is held (+0x120) and its +0x20 is not above
 * zero, the box about its held place, as far as the larger of its two reaches,
 * is the one its source is asked for: the source emptied, the box and the
 * section's components put in, and the source handed to the current view's
 * holder. A section that follows its body has the first record of the body
 * made empty. Called by FUN_0078b710 (0x78b7f0). */
void FUN_00206df0(Section013398d0 *section)
{
    if (section->unknown20 <= 0.0f && section->unknown120) {
        const Float4A &position = section->body->frame10.position;
        const float x = position.x + section->heldPosition.x;
        const float y = position.y + section->heldPosition.y;
        const float z = position.z + section->heldPosition.z;
        const float reach = fabsf(std::max(section->unknown18, section->unknown1c));
        section->box.low.set(x - reach, y - reach, z - reach, 1.0f);
        section->box.high.set(x + reach, y + reach, z + reach, 1.0f);
        FUN_01343a80(section->source);
        section->source->boxes.push(section->box);
        if (section->source->boxes.size()) {
            section->source->elements = section->elements;
            FUN_00c20dc0(&D_57c9390->currentView()->holder31e30, section->source);
        }
        if (section->following) {
            Object016c70d0 *record = section->body->held120.get();
            if (record->records30.size()) {
                Record00217500 &first = record->records30.at(0);
                first.unknownb0 = 0;
                first.unknownc0.set(1e9f, 1e9f, 1e9f, 1.0f);
                first.unknownd0.set(-1e9f, -1e9f, -1e9f, 1.0f);
            }
        }
    }
}
