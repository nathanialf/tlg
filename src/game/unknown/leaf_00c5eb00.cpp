/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b82c8.h"
#include "tlg_game_object016b8560.h"
#include "tlg_game_object016b8640.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived names: the types of the settings the constructor makes */
extern Type00503fb0 *D_5946df8; /* PostProcessSettings */
extern Type00503fb0 *D_5949070; /* SkyBoxSettings */
extern Type00503fb0 *D_5949068; /* SkinningSettings */
extern Type00503fb0 *D_593a8b8; /* LightingSettings */
extern Type00503fb0 *D_5948c30; /* CommonShaderSettings */
extern Type00503fb0 *D_59383c8; /* CascadeSettings */

extern Object016b8560 *D_5938c30; /* derived name: the electricity effect's settings in use */

/* FUN_00c5e000, the constructor: the intensities and the size at their first
 * values; the five settings made under the object's name, an underscore and
 * two letters each; the default cascades' settings found by their name, the
 * electricity effect's taken as they are */
Object016b8640::Object016b8640(const Name &name) : Object016b85e0(name)
{
    indirectVertexIntensity = 1.0f;
    indirectGridIntensity = 1.0f;
    specularIntensity = 1.0f;
    shSpecularOcclusion = 1.0f;
    unknown284 = 0;
    unknown288 = 0;
    unknown28c = 0;
    indirectRenderMode = 0;
    averageLuminance = 1.0f;
    irradianceAtSamplePoint = 0;
    irradianceSamplePoint.set(0.0f, 0.0f, 0.0f, 0.0f);
    size.set(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f);
    envFlags = 0;

    String01331840 text("%s_", name.string());
    const u32 length = text.length;
    text.truncate(length);
    FUN_01346a00(&text, "pp");
    PostProcessSettings.set(D_5945a38->newObject(Name(text), D_5946df8));
    text.truncate(length);
    FUN_01346a00(&text, "sb");
    SkyBoxSettings.set(D_5945a38->newObject(Name(text), D_5949070));
    text.truncate(length);
    FUN_01346a00(&text, "sk");
    SkinningSettings.set(D_5945a38->newObject(Name(text), D_5949068));
    text.truncate(length);
    FUN_01346a00(&text, "li");
    LightingSettings.set(D_5945a38->newObject(Name(text), D_593a8b8));
    text.truncate(length);
    FUN_01346a00(&text, "sh");
    CommonShaderSettings.set(D_5945a38->newObject(Name(text), D_5948c30));

    static Name D_59394b8("_default_env_cs", false); /* derived name */
    CascadeSettings.set(findNamed<Object016b82c8>(D_59394b8, D_59383c8));
    ElectricityEffectSettings.set(D_5938c30);
    renderMode = 0;
    sortNode = 1;
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor FUN_00c55550 runs as a tail call. FUN_00c5f1b0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b8640::~Object016b8640() {}
