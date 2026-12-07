/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The types below are local to this unit while it is their only user; they
 * move to a header when a second one appears (tlg_hk_reflect.h has a
 * thousand includers). */

/* The loaded data's start as the pass reads it when it records the objects
 * it finished: the offset of the contents at +4 and the contents' type info
 * stored at +0x28. derived names. */
struct LoadedData0017e040 /* derived name */
{
    s32 unknown0;
    s32 contentsOffset; /* derived name */
    u8 unknown8[0x20];
    const hkTypeInfo *contentsInfo; /* derived name */
};

/* An object the pass finished: its type info and its offset from the
 * data's start. derived names. */
struct LoadedObject0017e040 /* derived name */
{
    const hkTypeInfo *info; /* derived name */
    int offset;             /* derived name */
};

/* An object whose class carries the hk.PostFinish attribute, kept for the
 * caller to run it (0x17e710). derived names. */
struct PostFinishObject0017e040 /* derived name */
{
    void *object;         /* derived name */
    const hkClass *klass; /* derived name */
};

/* derived name: a section's virtual fixups applied (the in-place loader's
 * pass over every section, 0x17e6e1): each entry (the object's offset, the
 * section holding its class name, the name's offset) finishes its object
 * through the type registry. With a list of loaded objects each object's
 * type info and offset are appended to it (and the contents' info kept);
 * without one the info is written over the entry's last two words. With a
 * class registry an object whose class carries hk.PostFinish is appended to
 * the post-finish list. */
// NONMATCHING: the type registry's slot 6 (FUN_0017d8d0) is declared without `virtual` in tlg_hk_reflect.h, so the call is direct; with it virtual (tried, header restored) the base unswitches the loop on loadedObjects and 3.3 here does not (519 bytes against 770; 17 blocks before LoopUnswitch).
void FUN_0017e040(const hkPackfileSectionHeader *fixupSection,
                  const hkPackfileSectionHeader *dataSection, char *fixupBase, char *dataBase,
                  const hkArray<hkPackfileSectionHeader *> &sections,
                  hkArray<LoadedObject0017e040> *loadedObjects, hkTypeInfoRegistry *typeRegistry,
                  const hkClassNameRegistry *classRegistry,
                  hkArray<PostFinishObject0017e040> *postFinish)
{
    const int *fixups = reinterpret_cast<const int *>(
        fixupBase + (fixupSection->virtualFixupsOffset + fixupSection->absoluteDataStart));
    char *dataStart = dataBase + dataSection->absoluteDataStart;
    LoadedData0017e040 *data = reinterpret_cast<LoadedData0017e040 *>(dataBase);
    for (int i = 0; i < (fixupSection->exportsOffset - fixupSection->virtualFixupsOffset) / 4;
         i += 3) {
        const int objectOffset = fixups[i];
        if (objectOffset == -1) {
            continue;
        }
        const hkPackfileSectionHeader *classSection = sections[fixups[i + 1]];
        const char *className = HK_NULL;
        if (classSection->localFixupsOffset != 0) {
            className = dataBase + (classSection->absoluteDataStart + fixups[i + 2]);
        }
        void *object = dataStart + objectOffset;
        const hkTypeInfo *info = typeRegistry->FUN_0017d8d0(object, className);
        if (info == HK_NULL) {
            continue;
        }
        if (loadedObjects) {
            LoadedObject0017e040 loaded;
            loaded.info = info;
            loaded.offset = objectOffset + dataSection->absoluteDataStart;
            loadedObjects->pushBack(loaded);
            if (object == dataBase + data->contentsOffset) {
                data->contentsInfo = info;
            }
        } else {
            int *entries = reinterpret_cast<int *>(
                dataBase + (dataSection->virtualFixupsOffset + dataSection->absoluteDataStart));
            entries[i + 1] = int(hkUlong(info) >> 32);
            entries[i + 2] = int(hkUlong(info));
        }
        if (classRegistry == HK_NULL) {
            continue;
        }
        const hkClass *klass = classRegistry->FUN_0017ec90(info->typeName);
        if (klass && klass->FUN_00004a40("hk.PostFinish")) {
            PostFinishObject0017e040 entry;
            entry.object = object;
            entry.klass = klass;
            postFinish->pushBack(entry);
        }
    }
}
