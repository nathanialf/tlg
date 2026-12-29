/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ba468.h"
#include "tlg_game_object016c77b8.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_objectvolumes.h"
#include "tlg_game_string01331840.h"
#include "tlg_hks_string.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type, registered "Entity" */
extern Type00503fb0 *D_5948eb8; /* derived name: the joint's type */
extern Type00503fb0 *D_5948ec8; /* derived name: the model's type, registered "Skeleton" */
extern int D_5945a14;           /* derived name: the count of the objects made */

/* a volume's tag (func_00640dc0.cpp's initializer) */
extern Name D_5810ae0; /* derived name */

extern template AtomicRef0045c470<Object016b9108>::~AtomicRef0045c470();
extern template unsigned
Array05943280<Ref00503fb0<Object016b9108>>::add(const Ref00503fb0<Object016b9108> &);

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int number); /* derived name */
void FUN_00c57220(Object016b85e0 *node);  /* derived name (leaf_00c57120.cpp) */

/* derived name: the object an entry names found, or made, in the record
 * (leaf_00c24ac0.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

/* derived name: an argument's string, null past the frame's top */
static inline const char *stringArgument(lua_State *state, int argument)
{
    HksObject *value = state->base + (argument - 1);
    return value < state->top ? FUN_00db6b20(state, value, 0) : 0;
}

/* derived name: a copy of an object, none for no object or a type with flag
 * 2 (as leaf_00811730.cpp's) */
static inline Object016b9108 *copyOf(Object016b9108 *source)
{
    if (source && !(source->type->flags & 2))
        return FUN_00cb8ac0(source->type, 1, source, __sync_add_and_fetch(&D_5945a14, 1));
    return 0;
}

/* derived name: the game's camera */
static inline GameCamera *gameCamera()
{
    return static_cast<GameCamera *>(D_57c9390->cameras40->camera(0).get());
}

/* "AddVolume( skeleton, bone )": a new volume of scale 2 under a bone, named
 * after it and the count of the bone's volumes; -1 for a failure. A function
 * of its own: its failures, a missing camera's too, meet at its end
 * (0x619081, 0x61909c to 0x61a517) before the command's test of -1
 * (0x61a525), where the short commands' go straight past it (0x618ff0) */
inline int addVolume(Object016abea0 *editor, lua_State *state) /* derived name */
{
    int result = -1;
    GameCamera *camera = gameCamera();
    const int arguments = argumentCount(state);
    if (camera && arguments >= 2) {
        const char *skeletonName = stringArgument(state, 2);
        const char *boneName = stringArgument(state, 3);
        Model0148a5e0 *skeleton =
            findNamed<Model0148a5e0>(Name(Name::intern(skeletonName)), D_5948ec8);
        Object016ba468 *root = skeleton ? static_cast<Object016ba468 *>(skeleton->parent) : 0;
        Joint0148a5e0 *bone = findNamed<Joint0148a5e0>(Name(Name::intern(boneName)), D_5948eb8);
        if (root && bone) {
            editor->entity.set(bone);
            FUN_00618ba0(editor);
            String01331840 name("GcObjVol_%s_%d", boneName, editor->volumes.get()->objects.size());
            Object016ac3a8 *volume =
                static_cast<Object016ac3a8 *>(D_5945a38->object(Name(name), D_58136c8));
            volume->slot28(1);
            volume->setScale(Float4A(2.0f, 2.0f, 2.0f, 2.0f));
            volume->slot25(D_5810ae0);
            volume->skeletonName = Name(root->baseName);
            volume->boneAssetName = Name(bone->name210);
            FUN_00c55dd0(volume, bone, 0);
            volumesOf(camera)->add(volume);
            editor->volumes.get()->add(volume);
            pushString(state, name.text);
            result = 1;
        }
    }
    return result;
}

/* a volume appended to the copies by its pointer, through a reference of its
 * own (as Object0135f9e0::add, 0x135f9e0, and Object016c81c0::add, 0xd68b80) */
static void appendVolume(Array01343a80<AtomicRef0045c470<Object016b9108>> &copies,
                         Object016ac3a8 *volume) /* derived name */
{
    const AtomicRef0045c470<Object016ac3a8> reference(volume);
    new (copies.appendOwned()) AtomicRef0045c470<Object016b9108>(reference);
}

/* "Save( )": the volumes of the condor's armoured skeleton made anew from the
 * plain one's, all of them taken out of the scene while the file would be
 * written, and put back; the file's path is pushed, -1 for a failure. A
 * function of its own, as addVolume (0x6193cf to 0x61a111) */
inline int saveVolumes(lua_State *state) /* derived name */
{
    int result = -1;
    Cameras057c9390 *cameras = D_57c9390->cameras40;
    GameCamera *camera = static_cast<GameCamera *>(cameras->camera(0).get());
    if (camera) {
        const Name name(volumesOf(camera)->name);
        Object0134f620 &volumes = volumesOf(camera)->objects;
        for (unsigned i = 0; i < volumes.size(); ++i) {
            Object016ac3a8 *volume = static_cast<Object016ac3a8 *>(volumes.at(i).get());
            volume->attr |= 0x20;
            volume->parent5a8 = volume->parent;
            FUN_00c57220(volume);
        }
        for (int i = volumes.size() - 1; i >= 0; --i)
            if (strstr(
                    Name(static_cast<Object016ac3a8 *>(volumes.at(i).get())->skeletonName).string(),
                    "condorE_skeleton"))
                volumes.removeAt(i);
        Array01343a80<AtomicRef0045c470<Object016b9108>> copies;
        for (unsigned i = 0; i < volumes.size(); ++i) {
            Object016ac3a8 *volume = static_cast<Object016ac3a8 *>(volumes.at(i).get());
            char text[0x1000];
            strcpy(text, Name(volume->skeletonName).string());
            char *found = strstr(text, "condorA_skeleton");
            if (!found)
                continue;
            memcpy(found, "condorE_skeleton", strlen("condorE_skeleton"));
            Object016ac3a8 *copy = static_cast<Object016ac3a8 *>(copyOf(volume));
            copy->attr &= ~0x20;
            copy->skeletonName = Name(Name::intern(text));
            copy->parent5a8 = cameras->objects1e8[2];
            strcpy(text, copy->name.string());
            found = strstr(text, "condorA_skeleton");
            if (found) {
                memcpy(found, "condorE_skeleton", strlen("condorE_skeleton"));
                FUN_00cbc2d0(D_5945a38, copy, Name(Name::intern(text)));
            }
            appendVolume(copies, copy);
        }
        for (unsigned i = 0; i < copies.size(); ++i)
            volumes.add(copies.at(i));
        String01331840 path("game/camera/%s", name.string());
        for (unsigned i = 0; i < volumes.size(); ++i) {
            Object016ac3a8 *volume = static_cast<Object016ac3a8 *>(volumes.at(i).get());
            FUN_00c55dd0(volume, volume->parent5a8, 0);
        }
        pushString(state, path.text);
        result = 1;
    }
    return result;
}

/* a script function (FUN_0060a3e0 registers it, 0x60ad5f): a command of the
 * camera editor on the GameCamera's object volumes. What the command answers
 * is pushed, then whether it was carried out. */
int FUN_00618dc0(lua_State *state) /* derived name */
{
    int result = -1; /* the values a command has pushed, -1 for a failure */
    const CameraEditorMngr *manager =
        static_cast<CameraEditorMngr *>(D_57c9390->cameras40->editors1118.get());
    Object016abea0 *editor =
        manager ? static_cast<Object016abea0 *>(manager->editor(D_580ef28)) : 0;
    const int arguments = argumentCount(state);
    if (editor && arguments > 0) {
        const char *command = stringArgument(state, 1);
        if (strcmp(command, "SelectBone") == 0) {
            if (argumentCount(state) >= 2) {
                Object016b85e0 *bone = findNamed<Object016b85e0>(
                    Name(Name::intern(stringArgument(state, 2))), D_5939080);
                if (bone != editor->entity.get()) {
                    editor->entity.set(bone);
                    FUN_00618ba0(editor);
                }
                result = 0;
            }
        } else if (strcmp(command, "AddVolume") == 0) {
            result = addVolume(editor, state);
        } else if (strcmp(command, "DelVolume") == 0) {
            GameCamera *camera = gameCamera();
            const int count = argumentCount(state);
            if (camera && count >= 2 && volumesOf(camera)) {
                const Name name = nameArgument(state, 2);
                editor->entity.set(findNamed<Object016b85e0>(name, D_5939080));
                const Object0135f9e0 *selected = editor->volumes.get();
                Object0135f9e0 *volumes = volumesOf(camera);
                for (int i = selected->objects.size() - 1; i >= 0; --i) {
                    Object016ac3a8 *volume = volumeAt(selected, i);
                    const int index = volumes->objects.indexOf(Ref00503fb0<Object016b9108>(volume));
                    if (index != -1)
                        volumes->objects.removeAt(index);
                    FUN_00c57220(volume);
                    volume->removeLocked(volume->ref2a0.get());
                    volume->removeLocked(volume->ref290.get());
                    FUN_00c57220(volume);
                }
                FUN_00618ba0(editor);
            }
        } else if (strcmp(command, "GetVolume") == 0) {
            GameCamera *camera = gameCamera();
            const int count = argumentCount(state);
            if (camera && count >= 2 && volumesOf(camera)) {
                const Name name(Name::intern(stringArgument(state, 2)));
                const Object0135f9e0 *volumes = volumesOf(camera);
                for (unsigned i = 0; i < volumes->objects.size(); ++i) {
                    const Object016ac3a8 *volume = volumeAt(volumes, i);
                    if (volume->parent->name == name) {
                        pushString(state, volume->name.string());
                        result = 1;
                        break;
                    }
                }
            }
        } else if (strcmp(command, "Save") == 0) {
            result = saveVolumes(state);
        } else if (strcmp(command, "Load") == 0) {
            GameCamera *camera = gameCamera();
            if (camera) {
                Object016b9108 *found = 0;
                const Name name("game/camera/GcObjectVolumeList", false);
                if (FUN_00d44120(D_5938c40->unknown38, &found, name, 0)) {
                    FUN_0063d780(camera, static_cast<Object0135f9e0 *>(found));
                    pushString(state, name.string());
                    result = 1;
                }
            }
        }
    }
    if (result == -1) {
        pushBoolean(state, false);
        return 1;
    }
    pushBoolean(state, true);
    return result + 1;
}
