/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axes00b3f660.h"
#include "tlg_game_object016b5ae8.h"
#include "tlg_libc.h"

/* derived names: the camera at +0xa8 of the object the pointer at 0x57c9390
 * holds, as far as its axes at +0x20b0 (x and z read) */
struct Camera00b3f660 { /* derived name */
    u8 unknown0[0x20b0];
    Axes00b3f660 view; /* +0x20b0 */
};

struct Game00b3f660 { /* derived name */
    u8 unknown0[0xa8];
    Camera00b3f660 *camera; /* +0xa8 */
};

extern Game00b3f660 *D_57c9390;

/* derived names: the frame of each of 8 directions (index 1), each of 16
 * (index 2), and the frames and the mirror signs of the 8 and 16 directions
 * of the mirrored kinds (indices 4 and 5) */
static const float D_14f0d60[8] = {
#include "gen/D_14f0d60.inc"
};
static const float D_14f0dc0[16] = {
#include "gen/D_14f0dc0.inc"
};
static const float D_14f0d80[8] = {
#include "gen/D_14f0d80.inc"
};
static const float D_14f0da0[8] = {
#include "gen/D_14f0da0.inc"
};
static const float D_14f0e00[16] = {
#include "gen/D_14f0e00.inc"
};
static const float D_14f0e40[16] = {
#include "gen/D_14f0e40.inc"
};

/* derived name: an angle of 0 to 2 pi as a sector of `count`, kept from 0
 * to count - 1 (its whole part is the sector's number) */
static inline float sector(float angle, float count)
{
    const float scaled = angle * (count / 6.2831855f);
    const float low = scaled < 0.0f ? 0.0f : scaled;
    return low < count - 1.0f ? low : count - 1.0f;
}

/* derived names: slot 12 of the vtable at 0x16b5ae8 (its pointer at
 * 0x16b5b58) and, through the thunk 0xb3f8d0, slot 1 of the base at +0x58:
 * for each index of the record's chosen list whose body is not left out
 * (bit 2 of its +0x3c), the direction of the body's motion in the camera's
 * frame picks a sector of 8 or 16 by the object's index, and a row of four
 * floats is written: the entry's short at +0x0 (times the sector's mirror
 * sign for the indices 4 and 5), the sector's frame, the entry's x and z */
void Object016b5ae8::FUN_00b3f660(float *output, int, int record)
{
    const Entry016b5ae8 *entries = drawn();
    if (!entries)
        return;
    const Array05943280<unsigned> &list = records()->records.at(record).list(records()->variant);
    unsigned count = list.size();
    if (!count)
        return;
    const Entry0137c090 *bodies = records()->table->entries;
    float *rows = output + unknown64;
    const unsigned *indices = list.begin();
    unsigned written = 0;
    for (unsigned i = 0; i < count; ++i) {
        const unsigned index_ = indices[i];
        const Entry0137c090 &body = bodies[index_];
        if (body.flags3c & 4)
            continue;
        float *row = rows + written * unknown68;
        const Camera00b3f660 *camera = D_57c9390->camera;
        const Axes00b3f660 &view = camera ? camera->view : D_5821090;
        const float dx = body.position.x - body.previous.x;
        const float dy = body.position.y - body.previous.y;
        const float dz = body.position.z - body.previous.z;
        const float x = dx * view.axes[0].x + dy * view.axes[1].x + dz * view.axes[2].x;
        const float z = dx * view.axes[0].z + dy * view.axes[1].z + dz * view.axes[2].z;
        const float angle = atan2f(z, x);
        const Entry016b5ae8 &entry = entries[index_];
        float scale = entry.unknown0;
        float frame = 0.0f;
        const float turn = angle < 0.0f ? angle + 6.2831855f : angle;
        switch (dir8symmetry) {
        case 1:
        case 4: {
            const float at = sector(turn, 8.0f);
            switch (dir8symmetry) {
            case 1:
                frame = D_14f0d60[(int)at];
                break;
            case 4:
                frame = D_14f0d80[(int)at];
                scale *= D_14f0da0[(int)at];
                break;
            }
            break;
        }
        case 2:
        case 5: {
            const float at = sector(turn, 16.0f);
            switch (dir8symmetry) {
            case 2:
                frame = D_14f0dc0[(int)at];
                break;
            case 5:
                frame = D_14f0e00[(int)at];
                scale *= D_14f0e40[(int)at];
                break;
            }
            break;
        }
        }
        row[0] = scale;
        row[1] = frame;
        row[2] = entry.position.x;
        row[3] = entry.position.z;
        ++written;
    }
}
