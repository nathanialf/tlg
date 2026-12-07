/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

// NONMATCHING: every instruction the base's but one register exchange (the section array in
// r13 and the out section in r12, the base the reverse; 382 bytes for 379, the r13 base's
// zero displacement); sections[] or .data alike (round 1254D, 2 compiles).
void hkMemoryMeshShape::FUN_0002abd0(int sectionIndex, u8 accessFlags,
                                     hkMeshSection &sectionOut) const
{
    const Section &section = sections[sectionIndex];
    sectionOut.primitiveType = section.primitiveType;
    sectionOut.numPrimitives = section.numPrimitives;
    sectionOut.numIndices =
        FUN_000aa570(hkMeshSection::PrimitiveType(section.primitiveType), section.numPrimitives);
    sectionOut.vertexStartIndex = section.vertexStartIndex;
    sectionOut.indexType = section.indexType;
    sectionOut.transformIndex = section.transformIndex;
    sectionOut.boneMatrixMap = &section.boneMatrixMap;
    sectionOut.material = section.material;
    if (accessFlags & 2) {
        hkRefPtr<hkMeshVertexBuffer> vertexBuffer = section.vertexBuffer;
        sectionOut.vertexBuffer = vertexBuffer;
    } else {
        sectionOut.vertexBuffer = HK_NULL;
    }
    sectionOut.indices = HK_NULL;
    if ((accessFlags & 1) && section.indexType != 0) {
        if (section.indexType == 1) {
            sectionOut.indices = indices16.data + section.indexBufferOffset;
        } else {
            sectionOut.indices = indices32.data + section.indexBufferOffset;
        }
    }
    sectionOut.sectionIndex = sectionIndex;
}
