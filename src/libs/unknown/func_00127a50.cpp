/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

namespace
{
/* A custom primitive's vertex as three counts, by the width its words are
 * packed in: 11, 11 and 10 bits of a 32-bit word (0x127ed0 to 0x127f01, again
 * at 0x127f14 and 0x127f74), 5, 5 and 6 of a 16-bit one (0x128031 to
 * 0x128062, 0x128073, 0x1280cc) and 21, 21 and 22 of a 64-bit one (0x128180
 * to 0x1281b2, 0x1281c5, 0x12821f): each body stands three times in the
 * query's slot 3. derived names. */
/* The 32-bit word is loaded as a vector's first lane (vmovss, 0x127ed0), shifted
 * whole (vpsrld by 22 and by 11), each shifted copy spread over the lanes
 * (vpshufd 0) and masked to its own lane, the three ored (0x127ee4 to
 * 0x127efd; again 0x127f14 to 0x127f3e). The load is the float one: the
 * word put in as an integer (_mm_cvtsi32_si128) gives vmovd at 0x127ed0,
 * 0x127f14 and 0x127f74 where the base has vmovss (measured, round 2416X). */
inline Vec4 unpackVertex32(const u32 &word) /* derived name */
{
    const __m128i w = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(&word)));
    const __m128i x = _mm_and_si128(w, _mm_setr_epi32(0x7ff, 0, 0, 0));
    const __m128i y =
        _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(w, 11), 0), _mm_setr_epi32(0, 0x7ff, 0, 0));
    const __m128i z =
        _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(w, 22), 0), _mm_setr_epi32(0, 0, 0x3ff, 0));
    return _mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(x, z), y));
}

inline Vec4 unpackVertex16(u16 word) /* derived name */
{
    return _mm_cvtepi32_ps(_mm_setr_epi32(word & 0x1f, (word >> 5) & 0x1f, word >> 10, 0));
}

/* The 64-bit word is loaded as a vector's lower half (vmovq, 0x128180): the
 * first count is its low lane masked (0x128186), the third the upper lane
 * shifted by 10 and spread (vpsrld, vpshufd 0x55; 0x12818a to 0x128194), the
 * second the whole moved up two bytes and its second lane shifted by 5
 * (vpslldq 2, vpsrld; 0x12819c to 0x1281a6); again 0x1281c5 to 0x1281ee. */
inline Vec4 unpackVertex64(const u64 &word) /* derived name */
{
    const __m128i w = _mm_cvtsi64_si128(word);
    const __m128i x = _mm_and_si128(w, _mm_setr_epi32(0x1fffff, 0, 0, 0));
    const __m128i y =
        _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(w, 2), 5), _mm_setr_epi32(0, 0x1fffff, 0, 0));
    const __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(w, 10), 0x55),
                                    _mm_setr_epi32(0, 0, 0x3fffff, 0));
    return _mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(x, z), y));
}

/* The data run that holds a primitive: by halving while five or more runs
 * are left (the test at the loop's top with the halving's body next,
 * 0x127b72 to 0x127b7a; a run found there ends the search at once, 0x127ba2),
 * then run by run (0x127bc0 to 0x127bd4). Inferred: that the search is a
 * body of its own (the found run leaves from inside the first loop past the
 * second; no second site of it was read). derived name. */
const hknpCompressedMeshShapeTreeDataRun *
findDataRun(const hknpCompressedMeshShapeTreeDataRun *runs, int numRuns,
            int primitiveIndex) /* derived name */
{
    int lo = 0;
    int hi = numRuns - 1;
    while (hi - lo >= 4) {
        const int mid = (lo + hi) >> 1;
        const int d = primitiveIndex - runs[mid].index;
        if (d < 0) {
            hi = mid;
        } else if (d >= runs[mid].count) {
            lo = mid + 1;
        } else {
            return &runs[mid];
        }
    }
    const hknpCompressedMeshShapeTreeDataRun *run = &runs[lo];
    for (;;) {
        const int d = primitiveIndex - run->index;
        if (d >= 0 && d < run->count) {
            return run;
        }
        run++;
    }
}

/* The box of a primitive's leaf in its section's tree: the leaf is the
 * primitive's third index where the primitive is marked custom, else the
 * leaf that names the primitive (0x127cdf to 0x127d0d). A body of its own
 * by the frame's witness: the base keeps the two walks' boxes together, the
 * first walk's above the second's (0x127c15 at 0x130 and 0x127c4f at 0x100
 * above 0x127d14 at 0xe0 and 0x127d4e at 0xc0), under the unpacking's
 * stream (0x128296 at 0x158). Inferred: no second site of it was read.
 * derived name. */
void getPrimitiveAabb(const MeshTreeSectionView00104110 *view, int primitiveIndex,
                      hkAabb &aabb) /* derived name */
{
    const hkcdStaticMeshTreeBase::Section *section = view->section;
    if (view->primitives[primitiveIndex].getType() == hkcdStaticMeshTreeBase::Primitive::CUSTOM) {
        section->getNodeAabb(view->primitives[primitiveIndex].indices[2], aabb);
    } else {
        int leaf = -1;
        for (int i = 0; i < section->nodes.getSize(); i++) {
            const u8 data = section->nodes[i].data;
            if (!(data & 1) && (data >> 1) == primitiveIndex) {
                leaf = i;
                break;
            }
        }
        section->getNodeAabb(leaf, aabb);
    }
}

/* A custom primitive's vertices unpacked by the packing its record names.
 * The report names the mesh tree's own in-line file (line 499), and its
 * stream and buffer stand in the base's frame AHEAD of the query's boxes
 * and vertices (the stream at 0x158 above the boxes from 0x130 down, the
 * buffer at 0x880 above the two next indices at 0x878 and the vertices at
 * 0x170): locals of a body brought in line behind the node walks. Inferred:
 * where the body starts and ends and what it is handed (no second site of
 * it was read). derived name. */
void unpackCustomVertices(const MeshTreeSectionView00104110 *view, int primitiveIndex,
                          const hkAabb &aabb, int offset, int numVertices,
                          Vec4 *vertices) /* derived name */
{
    switch ((view->customPrimitives[view->primitives[primitiveIndex].indices[0]] >> 4) & 3) {
    case 0: {
        const u64 *words = view->vertices + offset;
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            vertices[i] =
                _mm_add_ps(view->origin, _mm_mul_ps(view->scale, unpackVertex64(words[i])));
            vertices[i + 1] =
                _mm_add_ps(view->origin, _mm_mul_ps(view->scale, unpackVertex64(words[i + 1])));
        }
        if (i < numVertices) {
            vertices[i] =
                _mm_add_ps(view->origin, _mm_mul_ps(view->scale, unpackVertex64(words[i])));
        }
        break;
    }
    case 1: {
        const Vec4 step = _mm_mul_ps(_mm_sub_ps(aabb.max, aabb.min), D_16dc740);
        const u32 *words = reinterpret_cast<const u32 *>(view->vertices + offset);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            vertices[i] = _mm_add_ps(aabb.min, _mm_mul_ps(step, unpackVertex32(words[i ^ 1])));
            vertices[i + 1] =
                _mm_add_ps(aabb.min, _mm_mul_ps(step, unpackVertex32(words[(i + 1) ^ 1])));
        }
        if (i < numVertices) {
            vertices[i] = _mm_add_ps(aabb.min, _mm_mul_ps(step, unpackVertex32(words[i ^ 1])));
        }
        break;
    }
    case 2: {
        const u16 *words = reinterpret_cast<const u16 *>(view->vertices + offset);
        const Vec4 step = _mm_mul_ps(_mm_sub_ps(aabb.max, aabb.min), D_16dc730);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            vertices[i] = _mm_add_ps(aabb.min, _mm_mul_ps(step, unpackVertex16(words[i ^ 3])));
            vertices[i + 1] =
                _mm_add_ps(aabb.min, _mm_mul_ps(step, unpackVertex16(words[(i + 1) ^ 3])));
        }
        if (i < numVertices) {
            vertices[i] = _mm_add_ps(aabb.min, _mm_mul_ps(step, unpackVertex16(words[i ^ 3])));
        }
        break;
    }
    default: {
        char assertBuf[512];
        BufferOstream ostr(assertBuf, sizeof(assertBuf));
        ostr.FUN_00008440("Compression method #")
            .FUN_000084c0(
                (view->customPrimitives[view->primitives[primitiveIndex].indices[0]] >> 4) & 3)
            .FUN_00008440(" not implemented");
        if (hkError::FUN_00014cb0(
                0x902f09ed, assertBuf,
                "..\\..\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl",
                499)) {
            HK_BREAKPOINT(0);
        }
        break;
    }
    }
}

/* The query the compressed mesh shape's slot 29 walks its mesh tree with
 * (vtable 0x16a3df0, local to the file: its address point 0x16a3e00 stored
 * by one bare lea), 0x30 bytes on the slot's stack: the input's mode, the
 * shape's convex radius, the input's scale and its value at +0x30. Slots 0
 * and 1 are its destructors (the folded empty bodies 0xadd50 and 0x21a00),
 * slot 2 accepts every key (the folded 0x40b0), slot 3 is the work on one
 * primitive (0x127b20), slot 4 returns the scale (0x128640). derived
 * names. */
class TreeQuery00127a50 : public MeshTreeQuery00104000
{
  public:
    TreeQuery00127a50(int mode_, float radius_, const Vec4 &scale_, int value_)
        : mode(mode_), radius(radius_), scale(scale_), value(value_)
    {
    }

    virtual bool unknownVirtual2(u32 key) const
    {
        return true;
    }

    virtual void unknownVirtual3(const MeshTreeSectionView00104110 *view, int primitiveIndex,
                                 hkGeometry *collector);

    virtual const Vec4 *unknownVirtual4() const;

    int mode;
    float radius;
    Vec4 scale;
    int value;
};

/* Slot 3 (0x127b20): a custom primitive of a section written as geometry.
 * The primitive's data run is found by halving while five or more runs are
 * left and then run by run (0x127b70 to 0x127bd4); its box is its leaf's in
 * the section's tree, the leaf its third index or, where the primitive is
 * not marked custom, the leaf that names it (0x127cdf to 0x127d0d); its
 * record is three 16-bit words at its first index: the shape in the low four
 * bits (a sphere, a capsule, a convex hull), the vertices' packing in the
 * next two, a radius of its own behind either of the top two, and the
 * vertices' count in the upper byte, then the vertices' place and the radius
 * as a half. The record is read through the view at each use, as the base
 * reads it again behind the radius's store (0x127e1f) and behind the report
 * (0x128325). The loops over the vertices take two at a time with the odd
 * one behind (0x127f09, 0x127f5f): the words of a pair stand swapped in the
 * 32-bit packing and in fours reversed in the 16-bit one. */
// NONMATCHING: the walk's text (round 2414X): 0x127b66 to 0x127ba8, the two zero stores 0x127c11 and 0x127d10
void TreeQuery00127a50::unknownVirtual3(const MeshTreeSectionView00104110 *view, int primitiveIndex,
                                        hkGeometry *collector)
{
    const hkcdStaticMeshTreeBase::Section *section = view->section;
    const hknpCompressedMeshShapeTreeDataRun *run =
        findDataRun(view->dataRuns, int(section->dataRuns.data & 0xff), primitiveIndex);
    const int material = run->value.data;

    hkAabb aabb;
    getPrimitiveAabb(view, primitiveIndex, aabb);

    float radius = this->radius;
    if (view->customPrimitives[view->primitives[primitiveIndex].indices[0]] & 0xc0) {
        hkHalf half;
        half.value = view->customPrimitives[view->primitives[primitiveIndex].indices[0] + 2];
        radius = half.getReal();
    }
    const int offset = view->customPrimitives[view->primitives[primitiveIndex].indices[0] + 1];
    const int numVertices =
        hkMath::min2(view->customPrimitives[view->primitives[primitiveIndex].indices[0]] >> 8, 112);
    Vec4 vertices[112];
    unpackCustomVertices(view, primitiveIndex, aabb, offset, numVertices, vertices);

    switch (view->customPrimitives[view->primitives[primitiveIndex].indices[0]] & 0xf) {
    case 0: {
        Vec4 scale = this->scale;
        Vec4 offset;
        FUN_00169c90(3, vertices, numVertices, value, scale, radius, offset);
        vertices[0] = _mm_add_ps(_mm_mul_ps(vertices[0], scale), offset);
        FUN_00188ed0(vertices[0], radius, 12, collector, material);
        break;
    }
    case 1: {
        Vec4 scale = this->scale;
        Vec4 offset;
        FUN_00169c90(3, vertices, numVertices, value, scale, radius, offset);
        /* Both ends are scaled before either is written back: the base
         * reads vertices[1] (0x1283e1) ahead of its store to vertices[0]
         * (0x1283ea), and both sums take the product first (0x1283dd,
         * 0x1283f3). */
        const Vec4 start = _mm_mul_ps(scale, vertices[0]);
        const Vec4 end = _mm_mul_ps(scale, vertices[1]);
        vertices[0] = _mm_add_ps(start, offset);
        vertices[1] = _mm_add_ps(end, offset);
        hkGeometry capsule;
        FUN_00189d70(vertices[0], vertices[1], radius, 1, 8, identityTransform(), &capsule);
        collector->FUN_00093c90(capsule, 0);
        break;
    }
    case 2: {
        Vec4 scale = this->scale;
        Vec4 offset;
        FUN_00169c90(0, vertices, numVertices, value, scale, radius, offset);
        FUN_001698f0(vertices, numVertices, mode, scale, offset, collector, radius, material);
        break;
    }
    }
}

/* Slot 4 (0x128640). */
const Vec4 *TreeQuery00127a50::unknownVirtual4() const
{
    return &scale;
}
} // namespace

int hknpCompressedMeshShape::FUN_00127a50(const hknpShapeSlot29Input &input,
                                          hkGeometry *geometry) const /* derived name */
{
    TreeQuery00127a50 query(input.mode, convexRadius, input.scale, input.value30);
    data->meshTree.FUN_00104000(geometry, &query, false, true, input.flag4);
    return 0;
}
