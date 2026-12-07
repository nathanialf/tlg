/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_massdescription00eaaf80.h"
#include "tlg_lib_unknown.h"

void FUN_00eaaf80(hknpShape *shape, const MassDescription00eaaf80 *description); /* derived name */

/* derived names: the shape of the description's kind that FUN_00eaaa30
 * builds here: the convex hull of the description's vertices (one point at
 * the origin when it has none), built without a convex radius under a
 * transform of the description's position, rotation (normalized) and
 * scale, then given its mass by FUN_00eaaf80 */
// NONMATCHING: single-unit 1 compile, the base's calls and stores in order but the frame (0xe8 for
// 0xc8: the base gives the transform's slot at -0x70 to the build settings once the matrix is
// made, so the transform's lifetime ends first), the scale's three floats kept in memory (two
// stores at -0xe0, `vmovsd` back) where they are built in a register here, and the vertices
// moved in the integer domain (`vpblendw`, `vmovdqa`: copied as a 16-byte aggregate) where the
// assignment here moves floats; the loop's index is also `movsxd`/`lea *3` in the base (no
// pointer increment). Round 1524D
hknpConvexShape *FUN_00ea5100(const MassDescription00eaaf80 *description) /* derived name */
{
    hkQsTransform transform;
    transform.translation = loadXYZ_0(description->position);
    transform.rotation.vec = loadUnaligned4(description->rotation);
    transform.rotation.normalize();
    const float scale[3] = {description->scale, description->scale, description->scale};
    transform.scale = loadXYZ_0(scale);
    hkMatrix4 matrix;
    transform.FUN_000114f0(matrix);

    hkArray<hkVector4> vertices;
    if (description->vertexCount) {
        for (int i = 0; i < description->vertexCount; ++i) {
            hkVector4 vertex;
            vertex.quad = loadXYZ_0(description->vertices + i * 3);
            vertices.pushBack(vertex);
        }
    } else {
        hkVector4 origin;
        origin.quad = _mm_setzero_ps();
        vertices.pushBack(origin);
    }

    ConvexBuildConfig000451e0 config;
    config.unknown4 = false;
    config.unknown8 = 1.0f;
    config.unknownC = true;
    config.unknownD = true;
    config.unknown20 = &matrix;
    hknpConvexShape *shape = FUN_00044710(hkStridedVertices(vertices), 0.0f, config);
    FUN_00eaaf80(shape, description);
    return shape;
}
