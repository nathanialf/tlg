/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

// NONMATCHING: 69 of 112 in the gate's compare, 112 of 112 by operation and order: one
// register exchange is left: the section array in r13 and the out section in r12,
// the base the reverse; 398 bytes for 379, r12's longer encodings and the alignment behind
// them. The clear flag's arm is written first, inferred from the base's two null stores
// (0x2ac73, 0x2ac7d): with it last the two arms become one block, 109 instructions.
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
    if (!(accessFlags & 2)) {
        sectionOut.vertexBuffer = HK_NULL;
    } else {
        hkRefPtr<hkMeshVertexBuffer> vertexBuffer = section.vertexBuffer;
        sectionOut.vertexBuffer = vertexBuffer;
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
