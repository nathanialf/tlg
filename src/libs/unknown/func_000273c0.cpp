/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

/* Each data type's size. Not file-local: its address is the base register of the load at 0x27467,
 * as an address read from the GOT is; a static table's is the index there. The rows are written at
 * build time from the user's executable (D18, config/data_schema.base.txt). */
extern const hkVertexFormat::ComponentSize D_14b8101[12] = {
#include "gen/D_14b8101.inc"
};

/* The vertex layout from a format: each element's offset in the vertex, the four-float ones first
 * so that they stay aligned, then the others at their own sizes rounded up to 4; the stride is
 * rounded to 16 when there is a four-float one. The count is tested once for both passes
 * (0x273eb): the second starts straight behind the first (0x27432). */
void hkMemoryMeshVertexBuffer::FUN_000273c0(const hkVertexFormat &newFormat)
{
    FUN_000270b0(&format, &newFormat);
    numVertices = 0;
    const int numElements = newFormat.numElements;
    int offset = 0;
    int alignment = 4;
    if (numElements > 0) {
        for (int i = 0; i < numElements; i++) {
            const hkVertexFormat::Element &element = newFormat.elements[i];
            if (element.dataType == hkVertexFormat::TYPE_VECTOR4) {
                elementOffsets[i] = offset;
                offset += element.numValues * 16;
                alignment = 16;
            }
        }
        for (int i = 0; i < numElements; i++) {
            const hkVertexFormat::Element &element = newFormat.elements[i];
            if (element.dataType != hkVertexFormat::TYPE_VECTOR4) {
                elementOffsets[i] = offset;
                const int size = element.dataType == hkVertexFormat::TYPE_ARGB32
                                     ? 4
                                     : D_14b8101[element.dataType].numBytes * element.numValues;
                offset = (offset + size + 3) & ~3;
            }
        }
    }
    vertexStride = (offset + alignment - 1) & -alignment;
    isSharable = newFormat.FUN_00027240() == hkVertexFormat::SHARING_ALL_SHARED;
}
