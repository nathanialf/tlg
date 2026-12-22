/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be610.h"

/* derived name: the complete destructor: the table emptied, the four
 * referenced objects dropped (each one set), the last first, the table of
 * bodies deleted, then the table's own destructor (its blocks freed). FUN_00ea4f60,
 * slot 1, is the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016be610::~Object016be610()
{
    entries8.clear();
    if (bodyQualities1040)
        bodyQualities1040->removeReference();
    if (motionProperties1038)
        motionProperties1038->removeReference();
    if (materials1030)
        materials1030->removeReference();
    if (pages1028)
        pages1028->removeReference();
    delete[] bodies1048;
}

/* derived name: the table of 0x400 bodies, a page allocator of 0x300000
 * bytes, the two libraries (an initial capacity of 16 each) and the body
 * qualities, set up from a default description (0xea50b7, 0xea50c6) */
int Object016be610::FUN_00ea4f80()
{
    bodies1048 = new Object00cef230 *[0x400];
    pages1028 = new PageAllocator(0x300000);
    if (!pages1028)
        return 0;
    materials1030 = new hknpMaterialLibrary(16);
    if (!materials1030)
        return 0;
    motionProperties1038 = new hknpMotionPropertiesLibrary(16);
    if (!motionProperties1038)
        return 0;
    bodyQualities1040 = new hknpBodyQualityLibrary;
    if (!bodyQualities1040)
        return 0;
    hknpBodyQualityLibraryCinfo cinfo;
    bodyQualities1040->FUN_00071330(cinfo);
    return 1;
}
