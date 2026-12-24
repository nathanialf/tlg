/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_characterrigidbodycinfo.h"

/* The type info's own callbacks, this file's (static, docs/DECISIONS.md
 * D39): the finish kept at 0x361c0 beside the initializer (its inline
 * finish constructor has nothing to fix up but the vtable), the cleanup
 * folded by the linker into 0x2d0. */
static void finishLoadedObjecthknpCharacterRigidBodyCinfo(void *object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.finishing = finishing;
    new (object) hknpCharacterRigidBodyCinfo(flag);
}

static void cleanupLoadedObjecthknpCharacterRigidBodyCinfo(void *object)
{
    static_cast<hknpCharacterRigidBodyCinfo *>(object)->~hknpCharacterRigidBodyCinfo();
}

/* The address of the class's vtable, read from an object finished in a
 * buffer (folded to the address point). derived name. */
static const void *vtableOfhknpCharacterRigidBodyCinfo()
{
    union {
        void *vtable;
        char buffer[sizeof(hknpCharacterRigidBodyCinfo)] __attribute__((aligned(16)));
    } object;

    hkFinishLoadedObjectFlag flag;
    flag.finishing = 0;
    new (object.buffer) hknpCharacterRigidBodyCinfo(flag);
    return object.vtable;
}

/* The members' attributes, which their records cite (constructed when the
 * file is initialized, so they are not const). */
static hkUiAttribute D_57be7c0(false, true, hkUiAttribute::HideCriteria(0), "", "", "", false,
                               false, false);
static hkUiAttribute D_57be7e8(false, true, hkUiAttribute::HideCriteria(0), "", "", "", false,
                               false, false);
static hkUiAttribute D_57be810(false, true, hkUiAttribute::HideCriteria(0), "", "", "", false,
                               false, false);
static hkUiAttribute D_57be838(false, true, hkUiAttribute::HideCriteria(0), "", "", "", false,
                               false, false);
static hkUiAttribute D_57be860(false, true, hkUiAttribute::HideCriteria(0), "", "", "", false,
                               false, false);
static hkRangeRealAttribute D_57be888(0.0f, 1000.0f, 0.0f, 1000.0f);
static hkRangeRealAttribute D_57be898(0.0f, 4.0f, 0.0f, 4.0f);
static hkRangeRealAttribute D_57be8a8(0.0f, 4.0f, 0.0f, 4.0f);
static hkUiAttribute D_57be8b8(false, true, hkUiAttribute::HideCriteria(0), "", "", "", false,
                               false, false);
static hkUiAttribute D_57be8e0(false, true, hkUiAttribute::HideCriteria(0), "", "", "", false,
                               false, false);
static hkRangeRealAttribute D_57be908(0.0f, 1.570796f, 0.0f, 1.570796f);
static hkRangeRealAttribute D_57be918(0.0f, 100000.0f, 0.0f, 100000.0f);
static hkRangeRealAttribute D_57be928(0.0f, 100.0f, 0.0f, 100.0f);
static hkRangeRealAttribute D_57be938(0.0f, 1.0f, 0.0f, 1.0f);
static hkRangeRealAttribute D_57be948(0.0f, 1.0f, 0.0f, 1.0f);

extern const hkClass D_57b8e10; /* derived name: hkUiAttribute's hkClass */
extern const hkClass D_57b8c90; /* derived name: hkRangeRealAttribute's hkClass */
extern const hkClass D_57b8910; /* derived name: hkDescriptionAttribute's hkClass */

/* The descriptions, the attributes, the member records and the members'
 * defaults, file-local (D17); the rows are written at build time from the
 * user's executable (D18, config/data_schema.base.txt). */
static const hkDescriptionAttribute D_16934e8[1] = {
#include "gen/D_16934e8.inc"
};
static const hkDescriptionAttribute D_1693500[1] = {
#include "gen/D_1693500.inc"
};
static const hkDescriptionAttribute D_1693518[1] = {
#include "gen/D_1693518.inc"
};
static const hkDescriptionAttribute D_1693530[1] = {
#include "gen/D_1693530.inc"
};
static const hkDescriptionAttribute D_1693548[1] = {
#include "gen/D_1693548.inc"
};
static const hkDescriptionAttribute D_1693580[1] = {
#include "gen/D_1693580.inc"
};
static const hkDescriptionAttribute D_1693598[1] = {
#include "gen/D_1693598.inc"
};
static const hkDescriptionAttribute D_16935b0[1] = {
#include "gen/D_16935b0.inc"
};
static const hkCustomAttributes::Attribute D_1693280[2] = {
#include "gen/D_1693280.inc"
};
static const hkCustomAttributes::Attribute D_16932b0[2] = {
#include "gen/D_16932b0.inc"
};
static const hkCustomAttributes::Attribute D_16932e0[2] = {
#include "gen/D_16932e0.inc"
};
static const hkCustomAttributes::Attribute D_1693310[2] = {
#include "gen/D_1693310.inc"
};
static const hkCustomAttributes::Attribute D_1693340[2] = {
#include "gen/D_1693340.inc"
};
static const hkCustomAttributes::Attribute D_1693370[1] = {
#include "gen/D_1693370.inc"
};
static const hkCustomAttributes::Attribute D_1693390[1] = {
#include "gen/D_1693390.inc"
};
static const hkCustomAttributes::Attribute D_16933b0[2] = {
#include "gen/D_16933b0.inc"
};
static const hkCustomAttributes::Attribute D_16933e0[2] = {
#include "gen/D_16933e0.inc"
};
static const hkCustomAttributes::Attribute D_1693410[2] = {
#include "gen/D_1693410.inc"
};
static const hkCustomAttributes::Attribute D_1693440[1] = {
#include "gen/D_1693440.inc"
};
static const hkCustomAttributes::Attribute D_1693460[1] = {
#include "gen/D_1693460.inc"
};
static const hkCustomAttributes::Attribute D_1693480[1] = {
#include "gen/D_1693480.inc"
};
static const hkCustomAttributes::Attribute D_16934a0[1] = {
#include "gen/D_16934a0.inc"
};
static const hkCustomAttributes::Attribute D_16934c0[1] = {
#include "gen/D_16934c0.inc"
};
static const hkCustomAttributes D_16934d8[1] = {
#include "gen/D_16934d8.inc"
};
static const hkCustomAttributes D_16934f0[1] = {
#include "gen/D_16934f0.inc"
};
static const hkCustomAttributes D_1693508[1] = {
#include "gen/D_1693508.inc"
};
static const hkCustomAttributes D_1693520[1] = {
#include "gen/D_1693520.inc"
};
static const hkCustomAttributes D_1693538[1] = {
#include "gen/D_1693538.inc"
};
static const hkCustomAttributes D_1693550[1] = {
#include "gen/D_1693550.inc"
};
static const hkCustomAttributes D_1693560[1] = {
#include "gen/D_1693560.inc"
};
static const hkCustomAttributes D_1693570[1] = {
#include "gen/D_1693570.inc"
};
static const hkCustomAttributes D_1693588[1] = {
#include "gen/D_1693588.inc"
};
static const hkCustomAttributes D_16935a0[1] = {
#include "gen/D_16935a0.inc"
};
static const hkCustomAttributes D_16935b8[1] = {
#include "gen/D_16935b8.inc"
};
static const hkCustomAttributes D_16935c8[1] = {
#include "gen/D_16935c8.inc"
};
static const hkCustomAttributes D_16935d8[1] = {
#include "gen/D_16935d8.inc"
};
static const hkCustomAttributes D_16935e8[1] = {
#include "gen/D_16935e8.inc"
};
static const hkCustomAttributes D_16935f8[1] = {
#include "gen/D_16935f8.inc"
};
static const hkClassMember D_1692fb0[18] = {
#include "gen/D_1692fb0.inc"
};
static const hknpCharacterRigidBodyCinfoDefaults D_14b93e8[1] = {
#include "gen/D_14b93e8.inc"
};

/* This file's static initializer (0x361e0): the members' attributes,
 * hknpCharacterRigidBodyCinfo's reflection over hkReferencedObject's
 * (eighteen members, their defaults) and type info. */
const hkClass D_57be740("hknpCharacterRigidBodyCinfo", &D_57b8640,
                        sizeof(hknpCharacterRigidBodyCinfo), 0, 0, 0, 0, D_1692fb0, 18, D_14b93e8,
                        0, 0, 3);
extern const hkTypeInfo D_57be790;
const hkTypeInfo D_57be790("hknpCharacterRigidBodyCinfo", "!hknpCharacterRigidBodyCinfo",
                           finishLoadedObjecthknpCharacterRigidBodyCinfo,
                           cleanupLoadedObjecthknpCharacterRigidBodyCinfo,
                           vtableOfhknpCharacterRigidBodyCinfo(),
                           sizeof(hknpCharacterRigidBodyCinfo));
