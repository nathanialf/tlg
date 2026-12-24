/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_lib_unknown.h"

/* The file the report names (the string at 0x14c730b). */
#define HKGP_CONVEX_HULL_INTERNALS_H                                                               \
    "..\\..\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h"

/* A vertex of the hull (derived names): the source's index in the low bits
 * of +0x1c, the integer position, the index in the hull. */
struct hkgpConvexHullVertex /* derived name */
{
    hkgpConvexHullVertex *next;
    u8 unknown8[0x14];
    s32 source;
    s32 x;
    s32 y;
    s32 z;
    u8 unknown2c[8];
    s32 index;

    /* The bits 24 to 29 are a float's exponent (the mask at 0xb0480). */
    int getSourceIndex() const
    {
        return source & ~0x3f000000;
    }

    /* By value: read ahead of the append's test (0xb0750). */
    int getIndex() const
    {
        return index;
    }
};

/* An edge of a triangle (derived names). */
struct hkgpConvexHullEdge /* derived name */
{
    hkgpConvexHullTriangle *triangle;
    s32 index;

    hkgpConvexHullEdge() : triangle(HK_NULL), index(0) {}

    hkgpConvexHullEdge(hkgpConvexHullTriangle *t, int i) : triangle(t), index(i) {}

    /* The null edge: a static of an inline function (its guard is taken at
     * 0xb0611 and both are reached through the GOT, 0xb05d5, 0xb0620). */
    static const hkgpConvexHullEdge &getNull()
    {
        static const hkgpConvexHullEdge D_57c87f0;
        return D_57c87f0;
    }

    hkgpConvexHullVertex *getStart() const
    {
        return triangle->vertices[index];
    }

    const hkgpConvexHullLink &getLink() const
    {
        return triangle->links[index];
    }

    /* The next edge round the triangle: 1, 2, 0 from two bits each of 9. */
    hkgpConvexHullEdge getNext() const
    {
        return hkgpConvexHullEdge(triangle, (9 >> (index * 2)) & 3);
    }
};

/* The order of the triangles by plane (the sort 0xb0dc0). derived name. */
struct TrianglePlaneLess /* derived name */
{
    bool operator()(const hkgpConvexHullTriangle *a, const hkgpConvexHullTriangle *b) const
    {
        return a->plane < b->plane;
    }
};

// NONMATCHING: 2,464 of 2,831 B, 567 instructions for 664, 407 by shape (round 2202X, run 5) under the library line's
// LLVM 3.3. The function lies in [0xaeb20, 0xc4990), which D22 and D99 give to LLVM 3.4: the same text under the prebuilt
// 3.4 at -O2 is 2,862 B, 591 by shape, with the vectorised move of 0xb0c80 (3.3 refuses a loop that reads and writes one
// object, LoopVectorize.cpp:2854 to 2860, and runs the pass above -O2 only). Open under 3.4: the storage of numFaces (esi
// in the base), the scan of the links at 0xb0660, the order of the corners' loads (0xb0a80 to 0xb0abf).
int hkgpConvexHullData::FUN_000b02b0(hkArray<int> &verticesPerFaceOut, hkArray<int> &indicesOut,
                                     bool useSourceIndices, bool startAtLargestCorner)
{
    if (!flag1ee) {
        char assertBuf[512];
        BufferOstream ostr(assertBuf, sizeof(assertBuf));
        ostr.FUN_00008440("No index available (")
            .FUN_00008550(value1e8)
            .FUN_00008440(
                ") hkgpConvexHull::buildIndices need to be called before this operation.");
        if (hkError::FUN_00014cb0(0x79f9d886, assertBuf, HKGP_CONVEX_HULL_INTERNALS_H, 358)) {
            HK_BREAKPOINT(0);
        }
    }

    verticesPerFaceOut.clear();
    verticesPerFaceOut.reserve(array68.getSize());
    indicesOut.clear();
    indicesOut.reserve(numVertices * 3);

    int numFaces = 0;
    if (dimension == 3) {
        hkArray<hkgpConvexHullTriangle *> triangles;
        triangles.reserve(numTriangles);
        for (hkgpConvexHullTriangle *t = firstTriangle; t; t = t->next) {
            triangles.pushBackUnchecked(t);
        }
        hkAlgorithm::quickSort(&triangles[0], triangles.getSize(), TrianglePlaneLess());
        const int numSorted = triangles.getSize();
        for (int i = 0; i < numSorted; i++) {
            hkgpConvexHullTriangle *triangle = triangles[i];
            if (triangle->plane != numFaces) {
                continue;
            }
            /* The first edge whose neighbour lies in another plane; the null
             * edge is read ahead of the search (0xb0653). */
            hkgpConvexHullEdge edge = hkgpConvexHullEdge::getNull();
            for (int j = 0; j < 3; j++) {
                if (triangle->links[j].getTriangle()->plane != numFaces) {
                    edge = hkgpConvexHullEdge(triangle, j);
                    break;
                }
            }
            if (!edge.triangle) {
                continue;
            }
            const hkgpConvexHullVertex *const first = edge.getStart();
            int count = 0;
            do {
                if (useSourceIndices) {
                    indicesOut.pushBack(edge.getStart()->getSourceIndex());
                } else {
                    indicesOut.pushBack(edge.getStart()->getIndex());
                }
                count++;
                edge = edge.getNext();
                /* The link is loaded once a step (0xb07d5): the triangle
                 * compared is the one walked to (0xb07da, 0xb07c0) and the
                 * index comes from the same link (0xb07c3). */
                hkgpConvexHullLink link = edge.getLink();
                while (link.getTriangle()->plane == numFaces) {
                    edge = hkgpConvexHullEdge(link.getTriangle(), link.getIndex()).getNext();
                    link = edge.getLink();
                }
            } while (edge.getStart() != first);
            verticesPerFaceOut.pushBack(count);
            numFaces++;
        }
    } else if (dimension == 2) {
        verticesPerFaceOut.pushBack(getNumVertices());
        if (useSourceIndices) {
            for (const hkgpConvexHullVertex *v = firstVertex; v; v = v->next) {
                indicesOut.pushBack(v->getSourceIndex());
            }
        } else {
            for (int i = 0; i < numVertices; i++) {
                indicesOut.pushBack(i);
            }
        }
        numFaces = 1;
    }

    if (numFaces && startAtLargestCorner) {
        hkArray<const hkgpConvexHullVertex *> hullVertices;
        int *indices = indicesOut.data;
        hullVertices.reserve(numVertices);
        for (const hkgpConvexHullVertex *v = firstVertex; v; v = v->next) {
            hullVertices.pushBack(v);
        }
        for (int face = 0; face < verticesPerFaceOut.getSize(); face++) {
            const int n = verticesPerFaceOut[face];
            if (n >= 3) {
                long largest = -1;
                int start = -1;
                for (int i = 0; i < n; i++) {
                    const hkgpConvexHullVertex &a = *hullVertices[indices[i]];
                    const hkgpConvexHullVertex &b = *hullVertices[indices[(i + 1) % n]];
                    const hkgpConvexHullVertex &c = *hullVertices[indices[(i + 2) % n]];
                    const int abX = b.x - a.x;
                    const int abY = b.y - a.y;
                    const int abZ = b.z - a.z;
                    const int acX = c.x - a.x;
                    const int acY = c.y - a.y;
                    const int acZ = c.z - a.z;
                    const long crossX = abY * acZ - abZ * acY;
                    const long crossY = abZ * acX - abX * acZ;
                    const long crossZ = abX * acY - abY * acX;
                    const long area = crossX * crossX + crossY * crossY + crossZ * crossZ;
                    if (area > largest) {
                        largest = area;
                        start = i;
                    }
                }
                if (start > 0) {
                    hkInplaceArray<int, 32> head;
                    head.setSize(start);
                    for (int i = 0; i < start; i++) {
                        head[i] = indices[i];
                    }
                    int *out = indices;
                    for (int i = start; i < n; i++) {
                        *out++ = indices[i];
                    }
                    for (int i = 0; i < start; i++) {
                        out[i] = head[i];
                    }
                }
            }
            indices += n;
        }
    }
    return numFaces;
}
