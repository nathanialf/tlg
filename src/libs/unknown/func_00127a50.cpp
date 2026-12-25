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
inline Vec4 unpackVertex32(u32 word) /* derived name */
{
    return _mm_cvtepi32_ps(_mm_setr_epi32(word & 0x7ff, (word >> 11) & 0x7ff, word >> 22, 0));
}

inline Vec4 unpackVertex16(u16 word) /* derived name */
{
    return _mm_cvtepi32_ps(_mm_setr_epi32(word & 0x1f, (word >> 5) & 0x1f, word >> 10, 0));
}

inline Vec4 unpackVertex64(u64 word) /* derived name */
{
    return _mm_cvtepi32_ps(
        _mm_setr_epi32(int(word & 0x1fffff), int((word >> 21) & 0x1fffff), int(word >> 42), 0));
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
// NONMATCHING: the first text, written from the listing (round 2412X)
void TreeQuery00127a50::unknownVirtual3(const MeshTreeSectionView00104110 *view, int primitiveIndex,
                                        hkGeometry *collector)
{
    const hkcdStaticMeshTreeBase::Section *section = view->section;
    const hknpCompressedMeshShapeTreeDataRun *runs = view->dataRuns;
    const hknpCompressedMeshShapeTreeDataRun *run;
    int lo = 0;
    int hi = int(section->dataRuns.data & 0xff) - 1;
    for (;;) {
        if (hi - lo < 4) {
            run = &runs[lo];
            for (;;) {
                const int d = primitiveIndex - run->index;
                if (d >= 0 && d < run->count) {
                    break;
                }
                run++;
            }
            break;
        }
        const int mid = (lo + hi) >> 1;
        const int d = primitiveIndex - runs[mid].index;
        if (d < 0) {
            hi = mid;
        } else if (d >= runs[mid].count) {
            lo = mid + 1;
        } else {
            run = &runs[mid];
            break;
        }
    }
    const int material = run->value.data;

    hkAabb aabb;
    if (view->primitives[primitiveIndex].getType() == hkcdStaticMeshTreeBase::Primitive::CUSTOM) {
        aabb = section->getNodeAabb(view->primitives[primitiveIndex].indices[2]);
    } else {
        int leaf = -1;
        for (int i = 0; i < section->nodes.getSize(); i++) {
            const u8 data = section->nodes[i].data;
            if (!(data & 1) && (data >> 1) == primitiveIndex) {
                leaf = i;
                break;
            }
        }
        aabb = section->getNodeAabb(leaf);
    }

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
        vertices[0] = _mm_add_ps(_mm_mul_ps(scale, vertices[0]), offset);
        vertices[1] = _mm_add_ps(_mm_mul_ps(scale, vertices[1]), offset);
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
