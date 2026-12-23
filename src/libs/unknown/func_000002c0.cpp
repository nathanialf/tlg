/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

/* derived name: the finish callback of hkMonitorStreamColorTable's type
 * info (0x57af3d0): construct the table in place from a loaded image through
 * its inline finish constructor, which has nothing to fix up but the
 * vtable. */
void FUN_000002c0(void *object, int finishing) /* derived name */
{
    hkFinishLoadedObjectFlag flag;
    flag.finishing = finishing;
    new (object) hkMonitorStreamColorTable(flag);
}

/* derived name: its cleanup callback (0x57af3e8): the table destroyed in
 * place through its virtual destructor. The linker folded the identical
 * callbacks of the other polymorphic classes onto this one, the first. */
void FUN_000002d0(void *object) /* derived name */
{
    static_cast<hkMonitorStreamColorTable *>(object)->~hkMonitorStreamColorTable();
}
