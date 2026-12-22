/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_node.h"
#include "tlg_game_soundsourceliner.h"
#include "tlg_libc.h"
#include "tlg_math.h"

struct Object057c9390 { /* derived name */
    u8 unknown0[0x78];
    Member057c9390_78 *unknown78;
};

extern Object057c9390 *D_57c9390;

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived names: slot 8 of SoundSourceLiner (vtable 0x16b67f0): an object not
 * linked yet is put in its class's list of the holder at +0x78 of the one at
 * 0x57c9390, under the holder's recursive lock, the link tested again there
 * (0xb51404), the list taking a reference of its own (as FUN_00a50a90,
 * leaf_00a50a90.cpp); then the byte at +0x248 is set. Nothing is done when
 * the object is linked already or there is no holder. */
void SoundSourceLiner::slot8()
{
    if (next || pprev)
        return;
    Member057c9390_78 *member = D_57c9390->unknown78;
    if (!member)
        return;
    member->lock.lock();
    if (!next && !pprev) {
        addReference(this);
        member->objectsb8.add(this);
    }
    member->lock.unlock();
    unknown248 = true;
}

/* slot 9 (0xb51590): the emitter given up, the names it and the elements
 * keep dropped. The rest only for an object still linked: the pool closed,
 * the references at +0x2b0 emptied, for the type 2 every element, and for
 * all types every volume, handed to FUN_00c57220 and its array emptied; then
 * the byte at +0x248 cleared when there is a holder, whose lock is taken and
 * given back with nothing done under it (0xb51a36 to 0xb51a83). */
void SoundSourceLiner::slot9()
{
    if (SndxEmitterExt.get()) {
        SndxEmitterExt.get()->unknown68 = 1;
        SndxEmitterExt.get()->parent_orgName = Name();
        SndxEmitterExt.clear();
    }
    lin_request = 0;
    num_enter = 0;
    if (!next && !pprev)
        return;
    pool250.shutdown();
    references2b0.clear(0);
    last_waterdepth = 0.0f;
    if (type == 2) {
        for (unsigned i = 0; i < elements.size(); ++i) {
            elements.at(i).get()->refEntityName.release();
            elements.at(i).get()->volumeName.release();
            FUN_00c57220(elements.at(i).get());
        }
        elements.clear(0);
    }
    for (unsigned i = 0; i < volumes.size(); ++i)
        FUN_00c57220(volumes.at(i).get());
    volumes.clear(0);
    if (Member057c9390_78 *member = D_57c9390->unknown78) {
        member->lock.lock();
        member->lock.unlock();
        unknown248 = false;
    }
}

/* slot 11 (0xb52b10): the debug view of a liner in use: the pool's word at
 * +0x48 reset, and with the holder's view on, two elements at least and bit
 * 0 of debugFlag clear, the first twenty elements' positions gathered and,
 * for each two neighbours, the arc from up to the way between them (the
 * draws it was made for are empty in the retail build; the rotation is still
 * made, 0xb52d3d) */
void SoundSourceLiner::slot11()
{
    if (!(unknown24 & 1) || !active)
        return;
    const Member057c9390_78 *member = D_57c9390->unknown78;
    if (!member)
        return;
    if (!member->unknown9c || !pool250.get() || elements.size() < 2 || (debugFlag & 1)) {
        if (pool250.get())
            pool250.get()->resetLayer();
        return;
    }
    pool250.get()->resetLayer();
    pool250.get()->renderableFlags |= 0x10;
    switch (type) {
    case 0:
    case 2:
    case 3:
    case 4: {
        Float4A points[20];
        int count = elements.size();
        if (count > 20)
            count = 20;
        for (int i = 0; i < count; ++i)
            points[i] = elements.at(i).get()->unknown120;
        for (int i = 0; i < count - 1; ++i) {
            const float dx = points[i + 1].x - points[i].x;
            const float dy = points[i + 1].y - points[i].y;
            const float dz = points[i + 1].z - points[i].z;
            const float scale = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
            const float cosine = scale * dy;
            const float angle =
                acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
            if (angle != 0.0f) {
                Object00206a90 rotation;
                FUN_00206950(&rotation, scale * dz, 0.0f, -(scale * dx), angle);
            }
        }
        break;
    }
    default:
        break;
    }
}
