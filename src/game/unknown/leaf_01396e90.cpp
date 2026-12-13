/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b5ae8.h"

/* derived name: six scales by the object's index (1, 1/4, 1/8, 1, 1/3, 1/5;
 * generated from the base by tools/gen_data_inc.py, docs/DECISIONS.md D18) */
extern const float D_15cf210[6];
const float D_15cf210[6] = {
#include "gen/D_15cf210.inc"
};

/* derived names: slot 7 of the vtable at 0x16b5ae8 (its pointer at
 * 0x16b5b30) and, through the thunk FUN_01396d40 (this - 0x38, the body
 * inlined), slot 0 of the base at +0x38: the record's scale set when there
 * is a record, then the constants' values from the object's fields, the
 * constants marked changed; returns 1. */
// NONMATCHING: 319 against 342 bytes; from +0x160 to +0x1ac every store is the base's in
// its order (the header field by field, the three quads built and copied). Left: the
// base keeps the null test of the record (`test rax, rax; je`, the record and the count
// read again in the taken arm by GVN's PRE) where this build drops the null arm
// (SimplifyCFG's removeUndefIntroducingPredecessor: the PRE phi's null operand, first used
// by the constants' load), and the base ends the values with a 16-byte copy of +0x160
// onto itself (`vmovups` load and store, align 4: two distinct IR pointers to the header)
int Object016b5ae8::FUN_01396e90(Context01396e90 *context)
{
    if (Record01396e90 *record = context->record)
        record->scale = Float4(1.0f / count, D_15cf210[index], unknownd8[0], unknownd8[1]);
    Constants01396e90 *constants = context->record->constants;
    Values01396e90 &values = constants->values;
    values.count = count;
    const int frames = unknownac + 1;
    values.frames = frames < 0 ? 0 : frames;
    values.index = index;
    values.unknownc = unknown94;
    values.vector = Float4A(unknownc0.x, unknownc0.y, unknownc0.z, unknownc0.w);
    values.quads[0] = Quad01396e90(unknownd0[0], unknownd0[1], unknownb0[0], unknownb0[1]);
    values.quads[1] = Quad01396e90(unknownb0[2], unknownb0[3], 0.0f, 0.0f);
    values.quads[2] = Quad01396e90(unknown7c, unknown80, unknown8c, 0.0f);
    constants->dirty = 1;
    return 1;
}
