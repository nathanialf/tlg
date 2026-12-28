/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_section013398d0.h"

extern template void Array05943280<Box013398d0>::push(const Box013398d0 &);

/* derived name: the section made ready and entered in the list of the sections. Its reach is the
 * larger of its two and what it moves by (+0x20). A section that follows its body hands it its
 * components, and where the body is a set of them (kind 2) the body's first record gets the box, for
 * the body to be drawn from; for every other section the box about the body's place is the one its
 * source is asked for, as in FUN_00206df0. Then what the section keeps is put on the heap of the
 * sections before the physics' step. */
void FUN_002075e0(Section013398d0 *section)
{
    const float reach =
        fabsf(std::max(section->unknown18, section->unknown1c) + section->unknown20);
    const float back = -reach; /* the lowest corner of the body's own box (0x207670) */
    bool drawn = false;
    if (section->following) {
        FUN_00215f30(section->body, section->elements);
        drawn = section->body->unknown8 == 2;
    }
    if (drawn) {
        Object016c70d0 *record = section->body->held120.get();
        if (record->records30.size()) {
            Record00217500 &first = record->records30.at(0);
            first.unknownb0 = 1;
            first.unknownc0.set(back, back, back, 1.0f);
            first.unknownd0.set(reach, reach, reach, 1.0f);
        }
        FUN_01343a80(section->source);
    } else {
        section->box.setAround(section->body->frame10.position, Float4A(reach, reach, reach, 0.0f));
        FUN_01343a80(section->source);
        section->source->boxes.push(section->box);
        if (section->source->boxes.size()) {
            section->source->elements = section->elements;
            FUN_00c20dc0(&D_57c9390->currentView()->holder31e30, section->source);
        }
    }
    section->contacts.setHeap(D_57c9f20.get());
    section->grid.setHeap(D_57c9f20.get());
    section->unknown230.setHeap(D_57c9f20.get());
    section->results.setHeap(D_57c9f20.get());
    section->triangleChanged = 0;

    D_57c9f70.lock.lock();
    D_57c9f70.pushOwned(Ref00503fb0<Section013398d0>(section));
    D_57c9f70.lock.unlock();
}
