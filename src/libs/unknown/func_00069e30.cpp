/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_neighborwelding.h"

/* The edges of a triangle, then of a quad, a bit each: by the edge's two
 * vertices, and both edges of a vertex (0x6a201, 0x6a227). The contents are
 * written at build time from the user's executable (D18). */
static const u8 D_14bee40[2][4][4] = {
#include "gen/D_14bee40.inc"
};
static const u8 D_14bee60[2][4] = {
#include "gen/D_14bee60.inc"
};

/* The records made and welded. Inline in the modifier's slot: the frame
 * holds this function's objects (-0xc70, -0xdb0, -0xdb8) before the
 * caller's tolerance (-0xdd0), and the solver's settings are loaded as an
 * argument, ahead of the records' room (0x69f49, used at 0x6a316). derived
 * name. */
static void weldNeighbors(const hknpWorldContextPool::Context *threadContext,
                          const hknpSolverInfo *solverInfo, const Vec4 &tolerance, const u32 *flags,
                          const hknpCdBodyForCollide &cdBodyA, const hknpCdBodyForCollide &cdBodyB,
                          hknpManifold *manifolds, int numManifolds)
{
    FixedLocalBuffer0006a4c0<SortRecord0014a340, 128> records;
    hknpShapeSlot22Output leaf;
    initLeaf(leaf, reinterpret_cast<const hkTransform &>(D_14b2060[29]));
    for (int i = 0; i < numManifolds; i++) {
        const hknpManifold &manifold = manifolds[i];
        SortRecord0014a340 &record = records.data[i];
        record.vectors[1] = manifold.normal;
        record.vectors[2].quad = *reinterpret_cast<const Vec4 *>(manifold.unknown80);
        const int numVerticesB = manifold.collisionCache->simplex.dimensions & 3;
        record.key.type = numVerticesB;
        if (!manifold.weldingType) {
            record.vectors[0].quad = _mm_setzero_ps();
            record.key.flag = 0;
        } else {
            record.vectors[0] = manifold.unknown20;
            record.key.flag = 1;
            const hknpManifoldCollisionCache &cache = *manifold.collisionCache;
            const u8 edges = cache.unknown15; /* tested at 0x6a1e6, used at 0x6a220 and 0x6a239 */
            if (edges && numVerticesB != 3) {
                const int numVertices = manifold.weldingType; /* read at 0x6a1f0 for both tables */
                /* The second body's part of the simplex, after the first's. */
                const u8 *vertexIdsB = &cache.simplex.vertexIds[cache.simplex.dimensions >> 6];
                if (numVerticesB == 2) {
                    if (D_14bee40[numVertices == 4][vertexIdsB[0]][vertexIdsB[1]] & edges) {
                        record.vectors[1] = record.vectors[0];
                    }
                } else {
                    if (D_14bee60[numVertices == 4][vertexIdsB[0]] & edges) {
                        record.vectors[1] = record.vectors[0];
                    }
                }
            }
        }
        const Vec4 cosAngle = _mm_dp_ps(record.vectors[0].quad, record.vectors[1].quad, 0x7f);
        if (_mm_ucomigt_ss(cosAngle, _mm_sub_ps(D_14b2060[3], D_14b2060[28]))) {
            record.key.type = 3;
            record.vectors[1] = record.vectors[0];
        } else if (record.key.type == 3 && !_mm_ucomige_ss(cosAngle, D_14b2060[2])) {
            record.key.type = 0;
        }
        const float distance = reinterpret_cast<const float *>(manifold.unknown80)[3];
        *reinterpret_cast<float *>(&record.key.value) =
            distance -
            _mm_cvtss_f32(cosAngle) * (_mm_cvtss_f32(tolerance) * _mm_cvtss_f32(D_14b2060[23]));
    }

    LocalBuffer<Vec4> verticesA(256);
    /* Loaded as a whole word before its test (0x6a2f9), D171. */
    const u32 weldingFlags = *flags;
    LinearCast000a8aa0 linearCast;
    LinearCast000a8aa0 *cast = HK_NULL;
    if (weldingFlags & 1 << 8) {
        if (FUN_0006ab30(solverInfo, cdBodyA, cdBodyB, tolerance, verticesA, linearCast) != 1) {
            cast = &linearCast;
        }
    }
    WeldingInfo0014a990 info;
    info.convexRadius = cdBodyA.rootShape->convexRadius;
    info.tolerance = _mm_cvtss_f32(tolerance);
    FUN_0014a990(manifolds, records.data, sizeof(hknpManifold), numManifolds, cdBodyA, cdBodyB,
                 leaf, threadContext->triangleShape0, info, cast);
}

void hknpNeighborWeldingModifier::FUN_00069e30(const hknpWorldContextPool::Context *threadContext,
                                               const ModifierSharedData *sharedData,
                                               const u32 *flags,
                                               const hknpCdBodyForCollide &cdBodyA,
                                               const hknpCdBodyForCollide &cdBodyB,
                                               hknpManifold *manifolds, int numManifolds)
{
    ThreadBuffer *stream = D_16dc078;
    stream->timerBegin("TtNeighborWelding");
    const hknpMaterial &bodyMaterialB = threadContext->materials[cdBodyB.body->materialId.value];
    const Vec4 tolerance =
        _mm_max_ps(_mm_max_ps(_mm_set1_ps(cdBodyA.material->weldingTolerance.getReal()),
                              _mm_set1_ps(cdBodyB.material->weldingTolerance.getReal())),
                   _mm_set1_ps(bodyMaterialB.weldingTolerance.getReal()));
    weldNeighbors(threadContext, sharedData->solverInfo, tolerance, flags, cdBodyA, cdBodyB,
                  manifolds, numManifolds);
    stream->timerEnd("Et");
}

/* The vertices of two sets that lie farthest along a direction each, both
 * sets' sizes a multiple of four: four candidates a set, the steps the two
 * have in common in one loop, then what is left of either (0x6ad70, 0x6b080,
 * 0x6b1a0; the common number is a minimum of two at 0x6ace2). derived name. */
static inline void supportingVertices(const Vec4 *verticesA, int numVerticesA,
                                      const Vec4 &directionA, const Vec4 *verticesB,
                                      int numVerticesB, const Vec4 &directionB, Vec4 &vertexAOut,
                                      Vec4 &vertexBOut)
{
    Vec4 bestA3 = verticesA[3];
    Vec4 bestA2 = verticesA[2];
    Vec4 bestA1 = verticesA[1];
    Vec4 bestA0 = verticesA[0];
    Vec4 dotA0 = _mm_dp_ps(directionA, bestA0, 0x7f);
    Vec4 dotA1 = _mm_dp_ps(directionA, bestA1, 0x7f);
    Vec4 dotA2 = _mm_dp_ps(directionA, bestA2, 0x7f);
    Vec4 dotA3 = _mm_dp_ps(directionA, bestA3, 0x7f);
    Vec4 bestB3 = verticesB[3];
    Vec4 bestB2 = verticesB[2];
    Vec4 bestB1 = verticesB[1];
    Vec4 bestB0 = verticesB[0];
    Vec4 dotB0 = _mm_dp_ps(directionB, bestB0, 0x7f);
    Vec4 dotB1 = _mm_dp_ps(directionB, bestB1, 0x7f);
    Vec4 dotB2 = _mm_dp_ps(directionB, bestB2, 0x7f);
    Vec4 dotB3 = _mm_dp_ps(directionB, bestB3, 0x7f);
    verticesA += 4;
    verticesB += 4;
    numVerticesA -= 4;
    numVerticesB -= 4;
    for (int i = hkMath::min2(numVerticesA, numVerticesB); i > 0; i -= 4) {
        const Vec4 dA0 = _mm_dp_ps(directionA, verticesA[0], 0x7f);
        const Vec4 dA1 = _mm_dp_ps(directionA, verticesA[1], 0x7f);
        const Vec4 dA2 = _mm_dp_ps(directionA, verticesA[2], 0x7f);
        const Vec4 dA3 = _mm_dp_ps(directionA, verticesA[3], 0x7f);
        const Vec4 betterA0 = _mm_cmplt_ps(dotA0, dA0);
        const Vec4 betterA1 = _mm_cmplt_ps(dotA1, dA1);
        const Vec4 betterA2 = _mm_cmplt_ps(dotA2, dA2);
        const Vec4 betterA3 = _mm_cmplt_ps(dotA3, dA3);
        dotA0 = _mm_blendv_ps(dotA0, dA0, betterA0);
        dotA1 = _mm_blendv_ps(dotA1, dA1, betterA1);
        dotA2 = _mm_blendv_ps(dotA2, dA2, betterA2);
        dotA3 = _mm_blendv_ps(dotA3, dA3, betterA3);
        bestA0 = _mm_blendv_ps(bestA0, verticesA[0], betterA0);
        bestA1 = _mm_blendv_ps(bestA1, verticesA[1], betterA1);
        bestA2 = _mm_blendv_ps(bestA2, verticesA[2], betterA2);
        bestA3 = _mm_blendv_ps(bestA3, verticesA[3], betterA3);
        verticesA += 4;
        numVerticesA -= 4;
        const Vec4 dB0 = _mm_dp_ps(directionB, verticesB[0], 0x7f);
        const Vec4 dB1 = _mm_dp_ps(directionB, verticesB[1], 0x7f);
        const Vec4 dB2 = _mm_dp_ps(directionB, verticesB[2], 0x7f);
        const Vec4 dB3 = _mm_dp_ps(directionB, verticesB[3], 0x7f);
        const Vec4 betterB0 = _mm_cmplt_ps(dotB0, dB0);
        const Vec4 betterB1 = _mm_cmplt_ps(dotB1, dB1);
        const Vec4 betterB2 = _mm_cmplt_ps(dotB2, dB2);
        const Vec4 betterB3 = _mm_cmplt_ps(dotB3, dB3);
        dotB0 = _mm_blendv_ps(dotB0, dB0, betterB0);
        dotB1 = _mm_blendv_ps(dotB1, dB1, betterB1);
        dotB2 = _mm_blendv_ps(dotB2, dB2, betterB2);
        dotB3 = _mm_blendv_ps(dotB3, dB3, betterB3);
        bestB0 = _mm_blendv_ps(bestB0, verticesB[0], betterB0);
        bestB1 = _mm_blendv_ps(bestB1, verticesB[1], betterB1);
        bestB2 = _mm_blendv_ps(bestB2, verticesB[2], betterB2);
        bestB3 = _mm_blendv_ps(bestB3, verticesB[3], betterB3);
        verticesB += 4;
        numVerticesB -= 4;
    }
    while (numVerticesA > 0) {
        const Vec4 dA0 = _mm_dp_ps(directionA, verticesA[0], 0x7f);
        const Vec4 dA1 = _mm_dp_ps(directionA, verticesA[1], 0x7f);
        const Vec4 dA2 = _mm_dp_ps(directionA, verticesA[2], 0x7f);
        const Vec4 dA3 = _mm_dp_ps(directionA, verticesA[3], 0x7f);
        const Vec4 betterA0 = _mm_cmplt_ps(dotA0, dA0);
        const Vec4 betterA1 = _mm_cmplt_ps(dotA1, dA1);
        const Vec4 betterA2 = _mm_cmplt_ps(dotA2, dA2);
        const Vec4 betterA3 = _mm_cmplt_ps(dotA3, dA3);
        dotA0 = _mm_blendv_ps(dotA0, dA0, betterA0);
        dotA1 = _mm_blendv_ps(dotA1, dA1, betterA1);
        dotA2 = _mm_blendv_ps(dotA2, dA2, betterA2);
        dotA3 = _mm_blendv_ps(dotA3, dA3, betterA3);
        bestA0 = _mm_blendv_ps(bestA0, verticesA[0], betterA0);
        bestA1 = _mm_blendv_ps(bestA1, verticesA[1], betterA1);
        bestA2 = _mm_blendv_ps(bestA2, verticesA[2], betterA2);
        bestA3 = _mm_blendv_ps(bestA3, verticesA[3], betterA3);
        verticesA += 4;
        numVerticesA -= 4;
    }
    while (numVerticesB > 0) {
        const Vec4 dB0 = _mm_dp_ps(directionB, verticesB[0], 0x7f);
        const Vec4 dB1 = _mm_dp_ps(directionB, verticesB[1], 0x7f);
        const Vec4 dB2 = _mm_dp_ps(directionB, verticesB[2], 0x7f);
        const Vec4 dB3 = _mm_dp_ps(directionB, verticesB[3], 0x7f);
        const Vec4 betterB0 = _mm_cmplt_ps(dotB0, dB0);
        const Vec4 betterB1 = _mm_cmplt_ps(dotB1, dB1);
        const Vec4 betterB2 = _mm_cmplt_ps(dotB2, dB2);
        const Vec4 betterB3 = _mm_cmplt_ps(dotB3, dB3);
        dotB0 = _mm_blendv_ps(dotB0, dB0, betterB0);
        dotB1 = _mm_blendv_ps(dotB1, dB1, betterB1);
        dotB2 = _mm_blendv_ps(dotB2, dB2, betterB2);
        dotB3 = _mm_blendv_ps(dotB3, dB3, betterB3);
        bestB0 = _mm_blendv_ps(bestB0, verticesB[0], betterB0);
        bestB1 = _mm_blendv_ps(bestB1, verticesB[1], betterB1);
        bestB2 = _mm_blendv_ps(bestB2, verticesB[2], betterB2);
        bestB3 = _mm_blendv_ps(bestB3, verticesB[3], betterB3);
        verticesB += 4;
        numVerticesB -= 4;
    }
    const Vec4 betterA01 = _mm_cmplt_ps(dotA0, dotA1);
    const Vec4 dotA01 = _mm_blendv_ps(dotA0, dotA1, betterA01);
    const Vec4 betterA23 = _mm_cmplt_ps(dotA2, dotA3);
    const Vec4 dotA23 = _mm_blendv_ps(dotA2, dotA3, betterA23);
    const Vec4 bestA01 = _mm_blendv_ps(bestA0, bestA1, betterA01);
    const Vec4 bestA23 = _mm_blendv_ps(bestA2, bestA3, betterA23);
    vertexAOut = _mm_blendv_ps(bestA23, bestA01, _mm_cmplt_ps(dotA23, dotA01));
    const Vec4 betterB01 = _mm_cmplt_ps(dotB0, dotB1);
    const Vec4 dotB01 = _mm_blendv_ps(dotB0, dotB1, betterB01);
    const Vec4 betterB23 = _mm_cmplt_ps(dotB2, dotB3);
    const Vec4 dotB23 = _mm_blendv_ps(dotB2, dotB3, betterB23);
    const Vec4 bestB01 = _mm_blendv_ps(bestB0, bestB1, betterB01);
    const Vec4 bestB23 = _mm_blendv_ps(bestB2, bestB3, betterB23);
    vertexBOut = _mm_blendv_ps(bestB23, bestB01, _mm_cmplt_ps(dotB23, dotB01));
}

// NONMATCHING: 2,176 bytes of 2,176, 385 instructions for 384. Left, in one place: the steps of the common loop, taken off
// the counts and put on the pointers behind it. The base rounds once and uses the value for both (`and esi, ~3`, 0x6ad10; `lea
// rdi, [rsi + 8]`, 0x6ad13); here the steps are shifted down once and up twice, 32 bits wide and 64. The padding
// before the loop (0x6ad61) and the place of the count's copy (0x6b017) are the other lines that differ.
int FUN_0006ab30(const hknpSolverInfo *solverInfo, const hknpCdBodyForCollide &cdBodyA,
                 const hknpCdBodyForCollide &cdBodyB, const Vec4 &tolerance,
                 LocalBuffer<Vec4> &verticesA, LinearCast000a8aa0 &cast)
{
    cast.transformA = *cdBodyA.transform;
    cast.minApproach = _mm_mul_ps(D_14b2060[25], solverInfo->unitScale);
    const Vec4 velocity =
        _mm_sub_ps(cdBodyA.motion->linearVelocity, cdBodyB.motion->linearVelocity);
    const Vec4 speedSquared = _mm_dp_ps(velocity, velocity, 0x7f);
    if (!_mm_ucomige_ss(speedSquared, _mm_mul_ps(cast.minApproach, cast.minApproach))) {
        return 1;
    }

    const Vec4 e = _mm_rsqrt_ps(speedSquared);
    const Vec4 invSpeed =
        _mm_mul_ps(_mm_mul_ps(e, _mm_load_ps(D_14b4360)),
                   _mm_sub_ps(_mm_load_ps(D_14b4390), _mm_mul_ps(speedSquared, _mm_mul_ps(e, e))));
    /* The velocity in the first body's frame. */
    const hkMatrix3 &rotation = cast.transformA.rotation;
    const Vec4 localVelocity = _mm_or_ps(_mm_or_ps(_mm_dp_ps(rotation.col0, velocity, 0x71),
                                                   _mm_dp_ps(rotation.col1, velocity, 0x72)),
                                         _mm_dp_ps(rotation.col2, velocity, 0x74));
    cast.normal = _mm_mul_ps(velocity, invSpeed);
    cast.path = _mm_mul_ps(invSpeed, localVelocity);
    cast.approachScale = _mm_mul_ps(speedSquared, invSpeed);

    const int numVertices = cdBodyA.rootShape->unknownVirtual9();
    cast.verticesA = cdBodyA.rootShape->unknownVirtual10(verticesA.data, numVertices);
    cast.numVerticesA = numVertices;

    /* How far the bodies move in the step, and half the first shape's
     * extent along the way. */
    const Vec4 reach = _mm_add_ps(_mm_mul_ps(cast.approachScale, solverInfo->vector20), tolerance);
    const Vec4 path = cast.path;
    Vec4 front;
    Vec4 back;
    supportingVertices(cast.verticesA, cast.numVerticesA, path, cast.verticesA, cast.numVerticesA,
                       _mm_xor_ps(path, _mm_set1_ps(-0.0f)), front, back);
    const Vec4 extent = _mm_dp_ps(_mm_sub_ps(front, back), path, 0x7f);
    cast.maxFraction = _mm_add_ps(_mm_add_ps(reach, _mm_mul_ps(extent, D_14b2060[18])),
                                  _mm_set1_ps(cdBodyA.rootShape->convexRadius));
    return 0;
}
