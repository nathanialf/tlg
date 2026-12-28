/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016ba468.h"
#include "tlg_game_objectvolumes.h"
#include "tlg_game_registry00cb8240.h"

/* each of the camera's volumes that belongs to the object's model (its
 * root's name) made a child of the model's joint it names, 1; 0 when the
 * object has no model, the model no root with one (bit 0 of +0x24, as
 * Object059453d8's flags, leaf_00613440.cpp), or there is no list */
int FUN_0063dae0(GameCamera *camera, Object016b9108 *object)
{
    Model0148a5e0 *model = FUN_00ca2f80(object);
    if (!model)
        return 0;
    Object016ba468 *root = static_cast<Object016ba468 *>(model->parent);
    if (!root || !(root->unknown24 & 1))
        return 0;
    const Object0135f9e0 *volumes = volumesOf(camera);
    if (!volumes)
        return 0;
    const Skeleton0148a5e0 skeleton = {model};
    for (unsigned i = 0; i < volumes->objects.size(); ++i) {
        Object016ac3a8 *volume = volumeAt(volumes, i);
        if (Name(volume->skeletonName) == root->baseName) {
            const s16 index = skeleton.jointIndex(Name(volume->boneAssetName));
            if (index != -1)
                FUN_00c55dd0(volume, model->joints.at(index).get(), 0);
        }
    }
    return 1;
}

/* derived name: the type the models register as ("Skeleton"); its table
 * lists every model made */
extern Type00503fb0 *D_5948ec8;

/* the camera's list at +0x2188 replaced; then each volume made a child of
 * the joint it names in the first model whose root has the volume's
 * skeleton name (FUN_0063dae0 for every model at once). Called by
 * FUN_00618dc0 (0x618f96). */
// NONMATCHING: 891 bytes vs 860 in a mini with joints.cpp, leaf_00cb8240.cpp, func_00c14bc0.cpp,
// leaf_00ebf3f0.cpp and leaf_0139e0d0.cpp (4 compiles). Left: the base loads the models' data and
// count once before the volumes' loop (`mov r13d, [rbp-0x48]; mov r8, [rbp-0x50]`, kept in
// registers and spilled), here the count once (GVN load PRE of the inner loop guard's load) and
// the data in each inner preheader (LICM; the loop's atomics keep it there); the stack guard's
// address held in r15 across the function
void FUN_0063d780(GameCamera *camera, Object0135f9e0 *volumes)
{
    camera->reference2188.set(volumes);
    Array01343a80<Object016b9108 *> models;
    FUN_00cb8240(D_5948ec8, &models);
    for (unsigned i = 0; i < volumes->objects.size(); ++i) {
        Object016ac3a8 *volume = volumeAt(volumes, i);
        for (unsigned j = 0; j < models.size(); ++j) {
            Model0148a5e0 *model = static_cast<Model0148a5e0 *>(models.at(j));
            Object016ba468 *root = static_cast<Object016ba468 *>(model->parent);
            if (!root || !(root->unknown24 & 1))
                continue;
            if (Name(volume->skeletonName) == root->baseName) {
                const Skeleton0148a5e0 skeleton = {model};
                const s16 index = skeleton.jointIndex(Name(volume->boneAssetName));
                if (index != -1)
                    FUN_00c55dd0(volume, model->joints.at(index).get(), 0);
                break;
            }
        }
    }
}
