/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00969010.h"

/* FUN_00961d90: the last step after FUN_00963120 to FUN_00964020 have filled
 * the record: what they made is handed to the record's owner (the
 * references, its renderable, the arrays of each kind of part and the three
 * parts it keeps one of), to the array of FUN_00963260's object and to the
 * renderable's two arrays. The swing set's object goes last in every array,
 * where there is one. Nothing without an owner and a renderable; the
 * renderable's part is left out without FUN_00963260's object. Called by
 * FUN_009643f0 and FUN_009668e0. The references get their size by setSize():
 * inferred from the growth, which has no test of the block's tag (0x961ebd)
 * where resize()'s has one (ownerOfBlock(), tlg_game_block.h). */
void FUN_00961d90(Record00963120 *record) /* derived name */
{
    if (!record->owner || !record->made10)
        return;

    unsigned extra = record->maded0 ? 1 : 0;
    record->owner->objects48.setSize(record->objects.size() + extra);
    Array00969010 &objects = record->owner->objects48;
    unsigned index = 0;
    for (unsigned i = 0, count = record->objects.size(); i < count; ++i)
        objects.at(index++) = record->objects.at(i);
    if (record->maded0)
        objects.at(index).set(record->maded0);

    record->owner->partsa8.resize(record->made48.size());
    Array05943280<Part00961d90_a8 *> &partsa8 = record->owner->partsa8;
    for (unsigned i = 0, count = partsa8.size(); i < count; ++i)
        partsa8.at(i) = record->made48.at(i);

    extra = record->maded0 ? 1 : 0;
    record->owner->parts68.resize(record->parts60.size() + extra);
    Array05943280<Part00969010_60 *> &parts68 = record->owner->parts68;
    index = 0;
    for (unsigned i = 0, count = record->parts60.size(); i < count; ++i)
        parts68.at(index++) = record->parts60.at(i);
    if (record->maded0)
        parts68.at(index) = record->maded0;

    record->owner->parts80.resize(record->parts78.size());
    Array05943280<Part00969010_78 *> &parts80 = record->owner->parts80;
    for (unsigned i = 0, count = parts80.size(); i < count; ++i)
        parts80.at(i) = record->parts78.at(i);

    if (!record->made20)
        return;
    record->owner->part98 = record->made20;

    Array05943280<Part00969010_90 *> &parts88 = record->made20->parts88;
    extra = record->maded0 ? 1 : 0;
    parts88.resize(record->parts90.size() + extra);
    index = 0;
    for (unsigned i = 0, count = record->parts90.size(); i < count; ++i)
        parts88.at(index++) = record->parts90.at(i);
    if (record->maded0)
        parts88.at(index) = record->maded0;

    record->owner->parta0 = record->madea8;

    extra = record->maded0 ? 1 : 0;
    record->owner->partsc0.resize(record->partsb0.size() + extra + 1);
    Array05943280<Part00969010_b0 *> &partsc0 = record->owner->partsc0;
    index = 0;
    for (unsigned i = 0, count = record->partsb0.size(); i < count; ++i)
        partsc0.at(index++) = record->partsb0.at(i);
    if (record->maded0)
        partsc0.at(index++) = record->maded0;
    partsc0.at(index) = record->made10;

    record->owner->partd8 = record->madec8;
    record->owner->renderable40.set(record->made10);

    extra = record->maded0 ? 1 : 0;
    record->made10->parts198.resize(record->made48.size() + (record->made18 ? 1 : 0) + (extra + 1));
    Array05943280<Part00961d90_198 *> &parts198 = record->made10->parts198;
    index = 0;
    parts198.at(index++) = record->made10;
    for (unsigned i = 0, count = record->made48.size(); i < count; ++i)
        parts198.at(index++) = record->made48.at(i);
    if (record->maded0)
        parts198.at(index++) = record->maded0;
    if (record->made18)
        parts198.at(index) = record->made18;
    for (unsigned i = 0; i < parts198.size(); ++i)
        parts198.at(i)->unknown8 = record->made10->unknown1f0;

    extra = 4 + (record->maded0 ? 1 : 0);
    record->made10->parts180.resize(record->made48.size() + (record->madec8 ? 1 : 0) + extra);
    Array05943280<Part00961d90_180 *> &parts180 = record->made10->parts180;
    index = 0;
    parts180.at(index++) = record->made10;
    parts180.at(index++) = record->made28;
    for (unsigned i = 0, count = record->made48.size(); i < count; ++i)
        parts180.at(index++) = record->made48.at(i);
    parts180.at(index++) = record->made20;
    parts180.at(index++) = record->madea8;
    if (record->madec8)
        parts180.at(index++) = record->madec8;
    if (record->maded0)
        parts180.at(index) = record->maded0;
}
