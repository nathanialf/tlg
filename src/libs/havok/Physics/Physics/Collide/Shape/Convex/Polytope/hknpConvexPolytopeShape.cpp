/* hknpConvexPolytopeShape.cpp: the convex polytope's builder, homed by the path string its warnings load (0x15246c, 0x1524cf). */
#include "tlg_lib_unknown.h"

/* The file this source's warnings name (the string at 0x14c9d6e). */
#define HK_CONVEX_POLYTOPE_SHAPE_CPP                                                               \
    "Y:\\NightlyJobs\\20141121-01\\Source\\Physics\\Physics\\Collide\\Shape\\Convex\\Polytope\\hknpConvexPolytopeShape.cpp"

/* derived names: the size of a polytope shape: the class, then the vertices
 * and the face planes (a vector each), the faces (4 bytes each) and the
 * indices (a byte each), the class and the faces rounded up to 16 and the
 * total too. In this file: the builder has it in line (0x152b56 to
 * 0x152b87), every other caller calls it. */
int hknpConvexPolytopeShape::FUN_001542f0(int numVertices, int numFaces, int numIndices,
                                          int sizeOfBaseClass)
{
    int size = (sizeOfBaseClass + 15) & ~15;
    size += numVertices * 16;
    size += numFaces * 16;
    size += (numFaces * 4 + 15) & ~15;
    size += numIndices;
    return (size + 15) & ~15;
}

/* The closest point of a triangle to a point: on its plane where the point
 * lies inside its three edges, else the nearest of the edges' closest points.
 * INFERRED as a function taken in line: the same code for one triangle, its
 * three blended constants made ahead of the test, stands in line in
 * FUN_000516d0 (0x51a7a to 0x51bf2, the constants from 0x519d2) and here in
 * the fan (0x153310 to 0x1534d5, the constants from 0x1532a9). derived
 * name. */
static inline Vec4 closestPointOnTriangle(const Vec4 &point, const Vec4 &a, const Vec4 &b,
                                          const Vec4 &c) /* derived name */
{
    const Vec4 ab = _mm_sub_ps(b, a);
    const Vec4 bc = _mm_sub_ps(c, b);
    const Vec4 ca = _mm_sub_ps(a, c);
    const Vec4 toPointA = _mm_sub_ps(point, a);
    const Vec4 toPointB = _mm_sub_ps(point, b);
    const Vec4 toPointC = _mm_sub_ps(point, c);
    const Vec4 normal = cross3(ab, bc);
    const Vec4 sides = _mm_or_ps(_mm_or_ps(_mm_dp_ps(normal, cross3(ab, toPointA), 0x71),
                                           _mm_dp_ps(normal, cross3(bc, toPointB), 0x72)),
                                 _mm_dp_ps(normal, cross3(ca, toPointC), 0x74));
    const Vec4 xyz = _mm_blend_ps(_mm_setzero_ps(), _mm_castsi128_ps(_mm_set1_epi32(-1)), 7);
    const Vec4 zeroXyz = _mm_blend_ps(D_14b2060[2], D_14b2060[38], 8);
    const Vec4 oneXyz = _mm_blend_ps(D_14b2060[3], D_14b2060[33], 8);
    Vec4 offset;
    if (_mm_testc_si128(_mm_castps_si128(_mm_and_ps(_mm_cmplt_ps(zeroXyz, sides), xyz)),
                        _mm_castps_si128(xyz))) {
        const Vec4 lengthSquared = _mm_dp_ps(normal, normal, 0x7F);
        const Vec4 distance =
            _mm_mul_ps(_mm_dp_ps(normal, toPointA, 0x7F), _mm_rcp_ps(lengthSquared));
        offset = _mm_mul_ps(normal,
                            _mm_andnot_ps(_mm_cmpeq_ps(lengthSquared, _mm_setzero_ps()), distance));
    } else {
        const Vec4 along =
            _mm_or_ps(_mm_or_ps(_mm_dp_ps(ab, toPointA, 0x71), _mm_dp_ps(bc, toPointB, 0x72)),
                      _mm_dp_ps(ca, toPointC, 0x74));
        const Vec4 lengthsSquared = _mm_or_ps(
            _mm_or_ps(_mm_dp_ps(ab, ab, 0x71), _mm_dp_ps(bc, bc, 0x72)), _mm_dp_ps(ca, ca, 0x74));
        Vec4 fraction = _mm_andnot_ps(_mm_cmpeq_ps(lengthsSquared, _mm_setzero_ps()),
                                      _mm_mul_ps(_mm_rcp_ps(lengthsSquared), along));
        fraction = _mm_blendv_ps(oneXyz, fraction, _mm_cmplt_ps(fraction, oneXyz));
        fraction = _mm_max_ps(zeroXyz, fraction);
        const Vec4 offsetA =
            _mm_sub_ps(toPointA, _mm_mul_ps(ab, _mm_shuffle_ps(fraction, fraction, 0x00)));
        const Vec4 offsetB =
            _mm_sub_ps(toPointB, _mm_mul_ps(bc, _mm_shuffle_ps(fraction, fraction, 0x55)));
        const Vec4 offsetC =
            _mm_sub_ps(toPointC, _mm_mul_ps(ca, _mm_shuffle_ps(fraction, fraction, 0xAA)));
        offset = _mm_blendv_ps(
            offsetB, offsetA,
            _mm_cmplt_ps(_mm_dp_ps(offsetA, offsetA, 0x7F), _mm_dp_ps(offsetB, offsetB, 0x7F)));
        offset = _mm_blendv_ps(
            offsetC, offset,
            _mm_cmplt_ps(_mm_dp_ps(offset, offset, 0x7F), _mm_dp_ps(offsetC, offsetC, 0x7F)));
    }
    return _mm_sub_ps(point, offset);
}

/* A vector scaled to unit length over x, y and z by the exact root, zero
 * where its squared length is not positive (0x15350d to 0x153530). INFERRED as
 * a function taken in line: the same root, test, division and mask stand in
 * FUN_0005e420 over four lanes (0x5e579 to 0x5e590). derived name. */
static inline Vec4 normalized3Exact(const Vec4 &v) /* derived name */
{
    const Vec4 lengthSquared = _mm_dp_ps(v, v, 0x7F);
    const Vec4 inverseLength = _mm_andnot_ps(_mm_cmple_ps(lengthSquared, _mm_setzero_ps()),
                                             _mm_div_ps(D_14b2060[3], _mm_sqrt_ps(lengthSquared)));
    return _mm_mul_ps(v, inverseLength);
}

/* The cosine between a face's normal and the way from a point to the closest
 * point of that face, a fan of triangles from its first vertex (0x153279 to
 * 0x15353b, in line there). INFERRED from the two tests joined at 0x15326b,
 * which stay apart when these locals are the edge loop's own. The corners are
 * indexed from the face's first index (0x1532a5), so both are loaded at each
 * step (0x153310, 0x153331). derived name. */
static inline Vec4 cosineToFace(Vec4 point, const hkArray<Vec4> &positions,
                                const hkArray<int> &vertexIndices, int firstIndex,
                                int numFaceVertices, const Vec4 &plane) /* derived name */
{
    Vec4 closest = _mm_setzero_ps();
    Vec4 smallestDistance = D_14b2060[33];
    for (int m = 1; m < numFaceVertices - 1; m++) {
        const Vec4 closestOnTriangle = closestPointOnTriangle(
            point, positions[vertexIndices[firstIndex]], positions[vertexIndices[firstIndex + m]],
            positions[vertexIndices[firstIndex + m + 1]]);
        const Vec4 toTriangle = _mm_sub_ps(closestOnTriangle, point);
        const Vec4 distance = _mm_dp_ps(toTriangle, toTriangle, 0x7F);
        if (_mm_cvtss_f32(distance) < _mm_cvtss_f32(smallestDistance)) {
            smallestDistance = distance;
            closest = closestOnTriangle;
        }
    }
    return _mm_dp_ps(normalized3Exact(_mm_sub_ps(closest, point)), plane, 0x7F);
}

// NONMATCHING: the base's size (5,827 B), 1,201 instructions for 1,204, 1,142 of the base's shape in order (round 2222X,
// run 4). Not equal, by address: 0x152c55 the vertices' end cut by an `and`, a movzx in the base; 0x152e70 the corner
// loop, which walks the kept indices by a pointer beside a 32-bit counter in the base; 0x1530b0 to 0x153147 the order
// of the constants' loads; 0x153291 n - 1 compared with 2 for the base's 1; 0x153310 the second corner loaded ahead of
// the third, the third first in the base. The two flags' tests are one jump and both corners are loaded at each step,
// as in the base, since cosineToFace() indexes from the face's first index (an address of two variable terms is not
// carried through a phi: LLVM 3.3, PHITransAddr.cpp:262).
/* The convex polytope of the vertices: their hull, simplified to the settings, its mass properties, its planes drawn
 * in by the radius, then the shape with its faces' smallest angles. derived name. */
hknpConvexPolytopeShape *FUN_001522a0(const hkStridedVertices &vertices, float convexRadius,
                                      const ConvexBuildConfig000451e0 &config) /* derived name */
{
    if (vertices.numVertices <= 0 || convexRadius < 0.0f) {
        return HK_NULL;
    }

    hkgpConvexHull hull;
    hkgpConvexHull::BuildConfig buildConfig;
    buildConfig.flagA = config.unknownD;
    if (hull.FUN_000b3950(vertices, buildConfig) < 2) {
        return HK_NULL;
    }

    /* A degenerate triangle ends the walk; the settings say whether it is
     * reported and whether the hull is then left as it is. */
    const Vec4 tolerance = _mm_set1_ps(1e-7f);
    const hkgpConvexHullTriangle *triangle = hull.FUN_000b6d10();
    for (; triangle; triangle = hull.FUN_000b6d00(triangle)) {
        Vec4 positions[3];
        /* The three corners by three calls (0x152390 to 0x1523e9). */
        positions[0] = hull.FUN_000bc840(hull.FUN_000b6d20(triangle, 0));
        positions[1] = hull.FUN_000bc840(hull.FUN_000b6d20(triangle, 1));
        positions[2] = hull.FUN_000bc840(hull.FUN_000b6d20(triangle, 2));
        if (FUN_00185520(positions[0], positions[1], positions[2], tolerance)) {
            break;
        }
    }
    bool skipSimplification = false; /* derived name */
    if (triangle) {
        skipSimplification = config.unknown30;
        if (config.unknown32) {
            if (skipSimplification) {
                HK_WARN(
                    0x127ac57, HK_CONVEX_POLYTOPE_SHAPE_CPP, 352,
                    "Convex hull contains degenerate triangles. Skipping simplification and shrinking.");
            } else {
                HK_WARN(
                    0x127ac58, HK_CONVEX_POLYTOPE_SHAPE_CPP, 357,
                    "Convex hull contains degenerate triangles. This may cause inaccuracies during simplification or shrinking.");
            }
        }
    }

    if (!skipSimplification) {
        hull.FUN_000b4e50(config.unknown0, 0xffff);
        if (hull.FUN_000b8a80() <= 1) {
            hull.FUN_000b3950(vertices, buildConfig);
        }
        if (hull.FUN_000b8a80() == 3) {
            hull.FUN_000b6d50(config.unknown0);
        }
    }

    const int maxVertices = hkMath::clamp(config.unknown2c, 1, 252); /* derived name */
    if (!skipSimplification || hull.FUN_000b6bf0() > maxVertices) {
        hull.FUN_000b4e50(hkMath::min2(config.unknown0, HK_REAL_EPSILON), maxVertices);
    }
    if (hull.FUN_000b8a80() <= 1) {
        hull.FUN_000b3950(vertices, buildConfig);
    }

    /* The mass properties of the solid with its radius: of the hull itself
     * when the radius is to be taken from it, else of a copy moved out. */
    hkRefPtr<hknpShapeMassProperties> massProperties;
    if (config.unknownD && hull.FUN_000bc7d0()) {
        hkRefPtr<hkgpConvexHull> massHull;
        if (config.unknown4 || convexRadius == 0.0f) {
            massHull = &hull;
        } else {
            massHull.setAndDontIncrementRefCount(hull.FUN_000b3700());
            massHull.pntr->FUN_000b9f20(convexRadius, hkgpConvexHull::ExpandConfig());
        }

        hkDiagonalizedMassProperties properties;
        hkTransform majorFrame;
        massHull.pntr->FUN_000bcc20(majorFrame, properties.inertiaTensor);
        properties.centerOfMass = majorFrame.translation;
        properties.majorAxisSpace.FUN_0001a1c0(majorFrame.rotation);
        properties.volume = massHull.pntr->FUN_000bca50();
        properties.mass =
            config.unknown18 < 0.0f ? -config.unknown18 * properties.volume : config.unknown18;
        properties.inertiaTensor =
            _mm_mul_ps(_mm_set1_ps(properties.mass * config.unknown14), properties.inertiaTensor);

        massProperties.setAndDontIncrementRefCount(new hknpShapeMassProperties());
        massProperties.pntr->compressedMassProperties.FUN_00026100(properties);
    }

    /* The planes drawn in by the radius (0x1527ac): as far as they went is
     * the shape's radius; a hull with more vertices for it is refused. */
    if (config.unknown4 && convexRadius > 0.0f) {
        if (skipSimplification) {
            convexRadius = hkMath::min2(convexRadius, 0.01f);
        } else {
            const int numHullVertices = hull.FUN_000b6bf0(); /* derived name */
            hkgpConvexHull::ExpandConfig shrinkConfig;
            shrinkConfig.unknown0 = 2;
            shrinkConfig.unknown8 = config.unknown8;
            convexRadius = -hull.FUN_000b9f20(-convexRadius, shrinkConfig);
            if (convexRadius < 0.0f || hull.FUN_000b6bf0() > numHullVertices) {
                return HK_NULL;
            }
        }
    }

    /* The arrays are freed before the properties are set (0x153703 to
     * 0x1537f2, then 0x153816): they end here. */
    hknpConvexPolytopeShape *shape = HK_NULL;
    {
        hkArray<Vec4> positions;
        hkArray<int> verticesPerFace;
        hkArray<int> vertexIndices;
        hkArray<Vec4> planes;
        hull.FUN_000b9dd0(1, positions);
        hull.FUN_000bce90(1, verticesPerFace, vertexIndices, true);
        hull.FUN_000bcdc0(planes);
        const int numHullFaces = planes.getSize(); /* derived name */
        if (numHullFaces != verticesPerFace.getSize() || positions.getSize() <= 0) {
            return HK_NULL;
        }

        /* Four faces at least and a multiple of four vertices, each with its
         * index in w; the last vertex repeated, the added planes far away. */
        const int numFaces = hkMath::max2(numHullFaces, 4);
        for (int i = 0; i < positions.getSize(); i++) {
            reinterpret_cast<int *>(&positions[i])[3] = i | 0x3f000000;
        }
        while (positions.getSize() & 3) {
            const Vec4 last = positions[positions.getSize() - 1];
            positions.pushBack(last);
        }
        while (verticesPerFace.getSize() < 4) {
            planes.expandOne() = _mm_setr_ps(0.0f, 0.0f, 0.0f, -1.84467265e+19f);
            verticesPerFace.pushBack(0);
        }

        const int numVertices = positions.getSize();
        const int numIndices = vertexIndices.getSize();
        const int numPlanes = planes.getSize(); /* read ahead of the allocation, 0x152ba8 */
        const int numBytes = hknpConvexPolytopeShape::FUN_001542f0(numVertices, numFaces,
                                                                   numIndices, config.unknown28);
        void *storage = D_16dc070->temp58->blockAlloc(numBytes);
        shape = new (storage) hknpConvexPolytopeShape(numVertices, numFaces, numIndices,
                                                      convexRadius, config.unknown28);
        shape->setMemSize(numBytes);

        Vec4 *shapeVertices = shape->vertices.beginBytes();
        Vec4 *shapePlanes = shape->planes.beginBytes();
        hknpConvexPolytopeShape::Face *faces = shape->faces.beginBytes();
        u8 *index = shape->indices.beginBytes();
        for (int i = 0; i < numVertices; i++) {
            shapeVertices[i] = positions[i];
        }
        for (int i = 0; i < numPlanes; i++) {
            shapePlanes[i] = planes[i];
        }

        /* Each face's indices as bytes, sixteen at most: of a larger face the
         * vertex whose corner spans the least area goes, one at a time. */
        const int *faceIndices = vertexIndices.begin();
        for (int i = 0; i < numHullFaces; i++) {
            const int numFaceVertices = verticesPerFace[i];
            int numFaceIndices = numFaceVertices;
            faces[i].firstIndex = u16(index - shape->indices.beginBytes());
            if (numFaceVertices > 16) {
                hkInplaceArray<u8, 64> kept;
                kept.setSize(numFaceVertices);
                for (int j = 0; j < numFaceVertices; j++) {
                    kept[j] = u8(faceIndices[j]);
                }
                for (; numFaceIndices > 16; numFaceIndices--) {
                    Vec4 smallestArea = D_14b2060[33];
                    int smallest = 0;
                    for (int j = 0; j < numFaceIndices; j++) {
                        const int previous = (j == 0 ? numFaceIndices : j) - 1;
                        const int next = (j + 1) % numFaceIndices;
                        const Vec4 vertex = shapeVertices[kept[j]];
                        const Vec4 toPrevious = _mm_sub_ps(shapeVertices[kept[previous]], vertex);
                        const Vec4 toNext = _mm_sub_ps(shapeVertices[kept[next]], vertex);
                        const Vec4 cross = cross3(toPrevious, toNext);
                        const Vec4 area = _mm_dp_ps(cross, cross, 0x7F);
                        if (_mm_cvtss_f32(area) < _mm_cvtss_f32(smallestArea)) {
                            smallestArea = area;
                            smallest = j;
                        }
                    }
                    kept.setSizeUnchecked(kept.getSize() - 1);
                    const int numToMove = kept.getSize() - smallest;
                    u8 *hole = &kept[smallest];
                    for (int j = 0; j < numToMove; j++) {
                        hole[j] = hole[j + 1];
                    }
                }
                for (int j = 0; j < numFaceIndices; j++) {
                    *index++ = kept[j];
                }
            } else {
                for (int j = 0; j < numFaceVertices; j++) {
                    *index++ = u8(faceIndices[j]);
                }
            }
            faces[i].numIndices = u8(numFaceIndices);
            faceIndices += numFaceVertices;
        }
        for (int i = numHullFaces; i < numFaces; i++) {
            faces[i] = faces[0];
        }
        shape->indices.size = u16(index - shape->indices.beginBytes());

        /* The smallest angle of each face to the ones it shares one vertex of
         * an edge with: from the edge's other end to the closest point of the
         * face, a fan of triangles from its first vertex. */
        int maxFaceVertices = 0; /* derived name */
        for (int i = 0; i < numHullFaces; i++) {
            maxFaceVertices = hkMath::max2(maxFaceVertices, verticesPerFace[i]);
            const int *const face = &vertexIndices[faces[i].firstIndex];
            const int numFaceVertices = faces[i].numIndices;
            Vec4 minCosine = D_14b2060[3];
            for (int j = 0; j < numHullFaces; j++) {
                if (j == i) {
                    continue;
                }
                const int numOtherVertices = faces[j].numIndices;
                if (numOtherVertices == 0 || numFaceVertices == 0) { /* 0x1535a2, 0x1531e1 */
                    continue;
                }
                for (int k = 0, previous = numOtherVertices - 1; k < numOtherVertices;
                     previous = k++) {
                    const int *const other = &vertexIndices[faces[j].firstIndex];
                    bool hasVertex = false;
                    bool hasPrevious = false;
                    for (int m = 0; m < numFaceVertices; m++) {
                        hasVertex = hasVertex || other[k] == face[m];
                        hasPrevious = hasPrevious || other[previous] == face[m];
                    }
                    int end;
                    if (hasVertex && !hasPrevious) {
                        end = previous;
                    } else if (hasPrevious && !hasVertex) {
                        end = k;
                    } else {
                        continue;
                    }
                    minCosine = _mm_min_ps(
                        minCosine, cosineToFace(positions[other[end]], positions, vertexIndices,
                                                faces[i].firstIndex, numFaceVertices, planes[i]));
                }
            }
            /* 255 steps to a half turn; what is added stands so in the base
             * (0x14c9d10), just under a half: not derived. */
            const int angle =
                int(hkMath::asin(_mm_cvtss_f32(minCosine)) * (255.0f / 3.14159265f) + 0.499980658f);
            faces[i].minHalfAngle = u8(hkMath::clamp(angle, 0, 255));
        }
        if (maxFaceVertices <= 16) {
            shape->flags |= hknpShape::SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES;
        }
    }

    if (config.unknownD) {
        if (!massProperties.pntr) {
            hkDiagonalizedMassProperties properties;
            shape->hknpShape::FUN_0006fc70(&config.unknown10, &properties);
            massProperties.setAndDontIncrementRefCount(new hknpShapeMassProperties());
            massProperties.pntr->compressedMassProperties.FUN_00026100(properties);
        }
        shape->setProperty(0xf100, massProperties.pntr);
    }
    if (config.unknown31) {
        shape->FUN_00153970(1);
    }
    return shape;
}
