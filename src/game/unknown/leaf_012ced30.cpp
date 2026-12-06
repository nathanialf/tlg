/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_simd.h"

/* derived names: a four-lane value copied as one register and read by lane */
struct Lanes012ced30 { /* derived name */

    Lanes012ced30 &operator=(const Lanes012ced30 &other)
    {
        v = other.v;
        return *this;
    }

    union {
        Vec4 v;

        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };
};

/* derived names: two of them (0x20 bytes), four to a pose from +0x60 */
struct Pair012ced30 {     /* derived name */
    Lanes012ced30 first;  /* +0x0 */
    Lanes012ced30 second; /* +0x10 */
};

struct Pose012ced30 { /* derived name */
    char unknown00[0x60];
    Pair012ced30 pairs[4]; /* +0x60 */
};

/* derived names: a 0x38-byte record of the source, its two inputs first */
struct Record012ced30 { /* derived name */
    float second;       /* +0x0 */
    float first;        /* +0x4 */
    char unknown08[0x30];
};

struct Source012ced30 { /* derived name */

    const Record012ced30 &recordAt(int index) const /* derived name */
    {
        return records[index];
    }

    char unknown00[0xd0];
    Record012ced30 records[1]; /* +0xd0 */
};

struct Object012ced30 { /* derived name */
    char unknown00[0x10];
    Source012ced30 *source; /* +0x10 */
    char unknown18[0x18];
    Pose012ced30 *pose; /* +0x30 */
    char unknown38[0x10];
    Pose012ced30 *basePose; /* +0x48 */
    char unknown50[0x14];
    int record; /* +0x64 */
    char unknown68[0x68];
    float secondPhase; /* +0xd0 */
    float firstPhase;  /* +0xd4 */
};

/* derived name: the pose reset to the base pose's four pairs, then one lane
 * of each scaled by a factor of the current record's two inputs. A factor
 * goes from its low value to 1 over the input's first three quarters (the
 * phase kept from -1 to 0) and from 1 to 1.05 over the last (the phase from
 * 0 to 1). */
void FUN_012ced30(Object012ced30 *self) /* derived name */
{
    const Record012ced30 &record = self->source->recordAt(self->record);
    const float first = record.first;
    const float second = record.second;
    float a;
    float b;
    float c;
    if (first < 0.75f) {
        const float t = first / 0.75f;
        a = (1.0f - t) * 0.6f + t;
        b = (1.0f - t) * 0.65f + t;
        self->firstPhase = t - 1.0f;
    } else {
        const float t = (first - 0.75f) / 0.25f;
        a = (1.0f - t) + t * 1.05f;
        b = a;
        self->firstPhase = t;
    }
    if (second < 0.75f) {
        const float t = second / 0.75f;
        c = (1.0f - t) * 0.575f + t;
        self->secondPhase = t - 1.0f;
    } else {
        const float t = (second - 0.75f) / 0.25f;
        c = (1.0f - t) + t * 1.05f;
        self->secondPhase = t;
    }
    for (int i = 0; i < 4; ++i) {
        self->pose->pairs[i] = self->basePose->pairs[i];
    }
    self->pose->pairs[0].first.y *= a;
    self->pose->pairs[1].first.y *= b;
    self->pose->pairs[2].first.z *= c;
    self->pose->pairs[3].first.z *= c;
}
