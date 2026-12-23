/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* hknpCompressedHeightFieldShape's destructor (0x175c00; the deleting
 * destructor 0x175cb0 beside it): the two arrays freed, the shape tags
 * first, then hknpHeightFieldShape's base destructor (0x12a8c0,
 * func_0012aa80.cpp). */
hknpCompressedHeightFieldShape::~hknpCompressedHeightFieldShape() {}
