/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

/* The type info's cleanup callback, this file's (static, docs/DECISIONS.md
 * D39): nothing to destroy, folded by the linker into the empty body 0x270;
 * no finish callback. */
static void cleanupLoadedObjecthkClass(void *object) /* derived name */
{
    static_cast<hkClass *>(object)->~hkClass();
}

/* hkClass's two enums and their items (0x168c8d0: the first of one item,
 * the second of two), and the pointer to the second, the flags' enum
 * (0x16dc130), defined with them elsewhere. derived names. */
extern const hkClassEnum D_168c8d0[];
extern const hkClassEnum *D_16dc130;

/* This file's static initializer (0x3a80): hkClass's ten member records (in
 * .bss), built at run time from the flags' enum pointer, then its class and
 * type info. */
hkClassMember D_57b7840[] = {
    {"name", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, 0, 0},
    {"parent", &D_57b77f0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 8, 0},
    {"objectSize", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x10, 0},
    {"numImplementedInterfaces", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0,
     0x14, 0},
    {"declaredEnums", &D_57b93e0, 0, hkClassMember::TYPE_SIMPLEARRAY, hkClassMember::TYPE_STRUCT, 0,
     0, 0x18, 0},
    {"declaredMembers", &D_57b7d18, 0, hkClassMember::TYPE_SIMPLEARRAY, hkClassMember::TYPE_STRUCT,
     0, 0, 0x28, 0},
    {"defaults", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, 0x400, 0x38, 0},
    {"attributes", &D_57b7ee8, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0x400,
     0x40, 0},
    {"flags", 0, D_16dc130, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT32, 0, 0, 0x48, 0},
    {"describedVersion", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x4c, 0}};
const hkClass D_57b77f0("hkClass", 0, sizeof(hkClass), 0, 0, D_168c8d0, 2, D_57b7840, 10, 0, 0, 0,
                        1);
extern const hkTypeInfo D_57b79d0;
const hkTypeInfo D_57b79d0("hkClass", "!hkClass", 0, cleanupLoadedObjecthkClass, 0,
                           sizeof(hkClass));
