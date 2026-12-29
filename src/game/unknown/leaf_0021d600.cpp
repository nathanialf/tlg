/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object00b89eb0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016ba730.h"

extern Type00503fb0 *D_5948f08; /* derived name: the type "SkinMesh" */

/* derived names: a vertex's bones and their weights, four or eight of them */
struct SkinWeights4 {
    int bones[4];
    float weights[4];
};

struct SkinWeights8 {
    int bones[8];
    float weights[8];
};

/* the registered "SkinCluster" (regs 0x5a8da68: 0x98 bytes; the names of the
 * fields are the registration's) */
class SkinCluster : public Object016b9108
{
  public:
    Array05943280<Name> boneNames; /* +0x28 */
    u8 unknown40[0x18];            /* +0x40: registered "bindPoseMatrices" */
    void *weights;                 /* +0x58: four or eight a vertex by the flags */
    u8 unknown60[0x28];            /* not traced */
    int numWeights;                /* +0x88 */
    unsigned flags;                /* +0x8c: bit 0: eight weights a vertex */
};

/* derived names: a triangle of a skinned mesh: its corners' bones and
 * weights and the bones' names; FUN_00786cb0 and FUN_007d7f90 hold one */
struct SkinTriangle0021d600 {
    int isWide;              /* +0x0: eight weights a corner, else four */
    SkinWeights8 corners[3]; /* +0x4 */
    Name names[3][8];        /* +0xc4 */
};

/* FUN_0021d600: the bones, weights and bone names of the three corners of a
 * skinned mesh's triangle, the last vertex first; 0 for a component that is no
 * SkinMesh or has no cluster, else 1 (an int: `test eax, eax` at 0x7d823d) */
int FUN_0021d600(SkinTriangle0021d600 *triangle, const Object016b9108 *component,
                 int index) /* derived name */
{
    if (!component || !component->isKindOfInLine(D_5948f08))
        return 0;
    const Object016ba730 *mesh = static_cast<const Object016ba730 *>(component);
    const SkinCluster *cluster = static_cast<const SkinCluster *>(mesh->heldF8.get());
    if (!cluster)
        return 0;
    const Object016ba190 *part = static_cast<const Object016ba190 *>(mesh->held100.get());
    const Object016baa48 *indices =
        static_cast<const Object00b8a230 *>(mesh->geometry().get())->unknown50;
    const unsigned base = mesh->baseVertexIndex;
    const unsigned first = index * 3 + part->baseElemIndex;
    const unsigned vertex0 = *reinterpret_cast<const u16 *>(
        static_cast<const char *>(indices->data()) + first * indices->stride);
    const unsigned second = first + 1;
    const unsigned vertex1 = *reinterpret_cast<const u16 *>(
        static_cast<const char *>(indices->data()) + second * indices->stride);
    const unsigned third = first + 2;
    const unsigned vertex2 = *reinterpret_cast<const u16 *>(
        static_cast<const char *>(indices->data()) + third * indices->stride);
    const void *const vertexWeights = cluster->weights;
    unsigned count;
    if (cluster->flags & 1) {
        const SkinWeights8 *weights = static_cast<const SkinWeights8 *>(vertexWeights);
        triangle->corners[0] = weights[base + vertex2];
        triangle->corners[1] = weights[base + vertex1];
        triangle->corners[2] = weights[base + vertex0];
        triangle->isWide = 1;
        count = 8;
    } else {
        const SkinWeights4 *weights = static_cast<const SkinWeights4 *>(vertexWeights);
        for (unsigned i = 0; i < 4; ++i) {
            triangle->corners[0].bones[i] = weights[base + vertex2].bones[i];
            triangle->corners[0].weights[i] = weights[base + vertex2].weights[i];
        }
        for (unsigned i = 0; i < 4; ++i) {
            triangle->corners[1].bones[i] = weights[base + vertex1].bones[i];
            triangle->corners[1].weights[i] = weights[base + vertex1].weights[i];
        }
        for (unsigned i = 0; i < 4; ++i) {
            triangle->corners[2].bones[i] = weights[base + vertex0].bones[i];
            triangle->corners[2].weights[i] = weights[base + vertex0].weights[i];
        }
        triangle->isWide = 0;
        count = 4;
    }
    for (unsigned corner = 0; corner < 3; ++corner) {
        for (unsigned i = 0; i < count; ++i)
            triangle->names[corner][i] = cluster->boneNames.at(triangle->corners[corner].bones[i]);
    }
    return 1;
}
