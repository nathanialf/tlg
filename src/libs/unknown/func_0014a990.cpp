/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_lib_neighborwelding.h"

// NONMATCHING: 1,670 bytes of 1,670, 362 instructions of 362, 353 of them equal. Left, in two places: the load of the
// record's type byte, ahead of the broadcast distance in the base (0x14ab5b) and behind it here; the two tests of a
// record's angle, whose jumps the base has as `jb` past the record (0x14ada4) and `jbe` on to it (0x14ade5), each
// followed by the jump the other way, and which here are `jae` and `ja` with the two ways exchanged. The padding at
// 0x14ae28 follows the second.
void FUN_0014a990(hknpManifold *manifolds, SortRecord0014a340 *records, int manifoldStride,
                  int numManifolds, const hknpCdBodyForCollide &cdBodyA,
                  const hknpCdBodyForCollide &cdBodyB, hknpShapeSlot22Output &leaf,
                  void *triangleShape, const WeldingInfo0014a990 &info, LinearCast000a8aa0 *cast)
{
    /* The nearest first, a face's before every edge's and corner's. */
    int numFaces = 0;
    for (int i = 0; i < numManifolds; i++) {
        SortRecord0014a340 &record = records[i];
        record.manifold = manifolds;
        record.index = i | 0x8000;
        const int bits = record.key.value;
        record.key.value = bits ^ (bits >> 31 | 0x80000000);
        if (record.key.type == 3) {
            record.key.value = 0;
            numFaces++;
        }
        manifolds =
            reinterpret_cast<hknpManifold *>(reinterpret_cast<char *>(manifolds) + manifoldStride);
    }
    hkAlgorithm::quickSort(records, numManifolds, hkAlgorithm::less<SortRecord0014a340>());

    const Vec4 tolerance = _mm_set1_ps(info.tolerance);
    FixedLocalBuffer0006a4c0<Vec4, 256> verticesB;
    for (int i = 0; i < numManifolds; i++) {
        SortRecord0014a340 &record = records[i];
        if (cast && record.index >= i) {
            const hknpManifold &manifold = *record.manifold;
            const u8 type = record.key.type; /* read ahead of the distance (0x14ab5b) */
            const Vec4 minDistance = _mm_set1_ps(manifold.minDistance);
            if (type != 3 || !manifold.collisionCache->unknown15) {
                const int isFar = _mm_ucomigt_ss(minDistance, _mm_mul_ps(tolerance, D_14b2060[20]));
                Vec4 margin = tolerance;
                if (record.key.flag) {
                    margin = D_14b2060[35];
                }
                const int result = FUN_0014a510(cdBodyA, cdBodyB, manifold, margin, *cast,
                                                verticesB.data, leaf, triangleShape);
                if (!result) {
                    Vec4 direction = manifold.normal.quad;
                    if (!FUN_000a8aa0(*cast, manifold.collisionCache->simplex, direction)) {
                        const Vec4 cosAngle = _mm_dp_ps(direction, record.vectors[0].quad, 0x7f);
                        const int isTriangleNormal =
                            _mm_ucomigt_ss(cosAngle, _mm_sub_ps(D_14b2060[3], D_14b2060[25]));
                        if (isFar | isTriangleNormal) {
                            record.vectors[1].quad = direction;
                            if (_mm_ucomigt_ss(minDistance, _mm_mul_ps(tolerance, D_14b2060[18]))) {
                                record.manifold->byte90 = 2;
                                continue;
                            }
                            if (!isTriangleNormal) {
                                continue;
                            }
                        }
                    }
                } else if (result == 3 && isFar) {
                    record.manifold->byte90 = 2;
                    continue;
                }
            }
        }

        /* The records behind this one that its plane covers: each is taken
         * out and its normal kept between its triangle's and this one's. */
        const Vec4 normal = record.vectors[1].quad;
        const Vec4 limit = _mm_add_ps(tolerance, _mm_dp_ps(normal, record.vectors[2].quad, 0x7f));
        for (int j = hkMath::max2(numFaces, i + 1); j < numManifolds; j++) {
            SortRecord0014a340 &other = records[j];
            if (other.index < i || !other.key.flag ||
                _mm_ucomigt_ss(_mm_dp_ps(normal, other.vectors[2].quad, 0x7f), limit)) {
                continue;
            }
            if (other.key.type == 1) {
                const Vec4 cosAngle =
                    _mm_dp_ps(other.vectors[0].quad, record.vectors[0].quad, 0x7f);
                if (_mm_ucomilt_ss(_mm_mul_ps(cosAngle, cosAngle), D_14b2060[18])) {
                    continue;
                }
            } else if (other.key.type == 2) {
                const Vec4 sinAngle =
                    _mm_dp_ps(cross3(other.vectors[0].quad, other.vectors[1].quad),
                              record.vectors[0].quad, 0x7f);
                if (!_mm_ucomile_ss(_mm_mul_ps(sinAngle, sinAngle), D_14b2060[28])) {
                    continue;
                }
            }
            other.index = i;
            const Vec4 weldNormal = record.vectors[1].quad;
            const Vec4 triangleNormal = other.vectors[0].quad;
            const Vec4 otherNormal = other.vectors[1].quad;
            const Vec4 cosWeldTriangle = _mm_dp_ps(weldNormal, triangleNormal, 0x7f);
            const Vec4 cosOtherWeld = _mm_dp_ps(otherNormal, weldNormal, 0x7f);
            const Vec4 cosOtherTriangle = _mm_dp_ps(otherNormal, triangleNormal, 0x7f);
            Vec4 clamped = _mm_blendv_ps(otherNormal, triangleNormal,
                                         _mm_cmplt_ps(cosOtherWeld, cosWeldTriangle));
            clamped =
                _mm_blendv_ps(clamped, weldNormal, _mm_cmplt_ps(cosOtherTriangle, cosOtherWeld));
            other.vectors[1].quad = clamped;
        }
    }

    /* The points moved and their distances measured along the new normals. */
    for (int i = 0; i < numManifolds; i++) {
        const SortRecord0014a340 &record = records[i];
        const Vec4 direction = record.vectors[1].quad;
        hknpManifold &manifold = *record.manifold;
        const Vec4 normal = manifold.normal.quad;
        if (allXYZ(_mm_cmpeq_ps(direction, normal))) {
            continue;
        }
        Vec4 minDistance = D_14b2060[33];
        const Vec4 cosAngle = _mm_dp_ps(normal, direction, 0x7f);
        const Vec4 correction = _mm_sub_ps(normal, _mm_mul_ps(direction, cosAngle));
        const Vec4 absCos = hkMath::quadFabs(cosAngle);
        const Vec4 radius = _mm_set1_ps(info.convexRadius);
        const int numPoints = manifold.numPoints;
        for (int p = 0; p < numPoints; p += 4) {
            Vec4 &distances4 = *reinterpret_cast<Vec4 *>(&manifold.distances[p]);
            const Vec4 distance = _mm_add_ps(radius, distances4);
            manifold.positions[0].quad = _mm_add_ps(_mm_mul_ps(correction, broadcast<0>(distance)),
                                                    manifold.positions[0].quad);
            manifold.positions[1].quad = _mm_add_ps(_mm_mul_ps(correction, broadcast<1>(distance)),
                                                    manifold.positions[1].quad);
            manifold.positions[2].quad = _mm_add_ps(_mm_mul_ps(correction, broadcast<2>(distance)),
                                                    manifold.positions[2].quad);
            manifold.positions[3].quad = _mm_add_ps(_mm_mul_ps(correction, broadcast<3>(distance)),
                                                    manifold.positions[3].quad);
            const Vec4 newDistance = _mm_sub_ps(_mm_mul_ps(absCos, distance), radius);
            minDistance = _mm_min_ps(minDistance, newDistance);
            distances4 = newDistance;
        }
        manifold.minDistance = _mm_cvtss_f32(horizontalMin<4>(minDistance));
        manifold.normal.quad = direction;
    }
}
