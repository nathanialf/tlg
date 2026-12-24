/* src/include/tlg_game_object016b8b70.h: the class whose vtable is at
 * 0x16b8b70, a base of game classes (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016B8B70_H
#define TLG_GAME_OBJECT016B8B70_H

#include "tlg_game_color0134a530.h"
#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_compiledshader.h"
#include "tlg_game_creation.h"
#include "tlg_game_float2.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d30550.h"
#include "tlg_game_object0134f620.h"

/* derived names: the class whose vtable is at 0x16b8b70
 * (config/vtables.derived.base.txt, stored by its constructor 0xc9ac00 and
 * its complete destructor 0xc9b6e0, the row named for it, D15), derived
 * from Object016ba268 (the destructor ends in a call of 0xd30550), 0x1e8
 * bytes of data (the constructor's last stores at +0x1e0 and +0x1e4; the
 * derived class's first member is at +0x1e8), aligned to 16 by the vectors
 * at +0x130 and +0x140 (the constructor's aligned stores). Its objects
 * are entered by number in the table at 0x593b140 (FUN_00c99f90), the
 * number kept at +0x16c, 0xffffffff while out of it. The complete
 * destructor (leaf_00c9b6e0.cpp, the class's key function, so that file
 * emits the vtable) takes the object out of the table under the table's
 * lock, the last entry moved into its place; then the members' destructors
 * run, last first, and the base's. FUN_00c9bef0, slot 1, is the deleting
 * one. The classes derived from it tail-call that destructor from their own
 * (leaf_00cca6c0.cpp). The other slots are not traced. The type registers
 * as "MaterialDefinition" (0x593ab28, FUN_00c93c40 0xc99cf3: 0x1f0 bytes,
 * parent RenderResource); the names CustomShader, customTextureUsage and
 * customParamArray are the registration's. */
/* derived names: an index and its weight, -1 and 1 when made (the
 * constructor's member stores at +0x98, +0x1a8 and +0x1b0) */
struct Weight00c9ac00 { /* derived name */

    Weight00c9ac00() : index(-1), weight(1.0f) {}

    int index;    /* +0x0 */
    float weight; /* +0x4 */
};

/* derived name: a rectangle copied, its last two floats then taken down to a multiple of a
 * step's inverse in each axis; a step of 1 or less leaves the float as copied */
inline void snapTilePan(Float4A &snapped, const Float4A &rect, const float *step)
{
    snapped = rect;
    const float width = step[0];
    const float height = step[1];
    if (width > 1.0f)
        snapped.z = floorf(width * rect.z) / width;
    if (height > 1.0f)
        snapped.w = floorf(height * rect.w) / height;
}

class Object016b8b70 : public Object016ba268 /* derived name */
{
  public:
    /* 0xc9ac00: the base's constructor inlined, the members in their
     * order, then eight of the references set from the record at +0x38 of
     * the global record (read once) and the fields given their first
     * values */
    Object016b8b70(const Name &name);
    virtual ~Object016b8b70();

    /* derived name: both tile pans snapped to uvScrollSnap. In line in FUN_00c99ea0,
     * FUN_00c9a9d0 and FUN_00d418a0 (0xd419b6 to 0xd41a8d) */
    void snapTilePans()
    {
        snapTilePan(snappedTilePan, texTilePan, &uvScrollSnap.x);
        snapTilePan(snappedDetailTilePan, detailTilePan, &uvScrollSnap.z);
    }

    /* +0x40 to +0x90: eleven counted references, released last first by
     * the destructor (0xc9b93d to 0xc9bec2); Object016b91f0's constructor
     * sets +0x60 again (0xcca118), and FUN_009690d0, FUN_00969330,
     * FUN_009694b0 and FUN_00969670 read +0x50, +0x58, +0x78 and +0x60 for
     * what an empty slot of its arrays gets */
    Ref00503fb0<Object016b9108> reference40; /* +0x40 */

  public:
    Ref00503fb0<Object016b9108> CustomShader; /* +0x48 */

    Ref00503fb0<Object016b9108> reference50; /* +0x50 */
    Ref00503fb0<Object016b9108> reference58; /* +0x58 */
    Ref00503fb0<Object016b9108> reference60; /* +0x60 */
    Ref00503fb0<Object016b9108> reference68; /* +0x68 */
    Ref00503fb0<Object016b9108> reference70; /* +0x70 */
    Ref00503fb0<Object016b9108> reference78; /* +0x78 */
    Ref00503fb0<Object016b9108> reference80; /* +0x80 */
    Ref00503fb0<Object016b9108> reference88; /* +0x88 */
    Ref00503fb0<Object016b9108> reference90; /* +0x90 */

  private:
    /* the names from +0x98 on are the registration's (FUN_00c93c40,
     * MaterialDefinition), the types its kinds: 7 a vector, 9 a colour, 5 a
     * pair of floats */

  public:
    Value0134a530 color; /* +0x98: set by CondorBeakColorAnim's reset() */

  private:
    float specularIntensity;           /* +0xa0 */
    float roughnessScale;              /* +0xa4 */
    float bumpScale;                   /* +0xa8 */
    float emissiveIntensity;           /* +0xac */
    float alphaThreshold;              /* +0xb0 */
    float refractionAmount;            /* +0xb4 */
    float refractionScale;             /* +0xb8 */
    float incidenceAngleRampIntensity; /* +0xbc */
    float incidenceAngleMaxIntensity;  /* +0xc0 */
    float incidenceAngleRampRange;     /* +0xc4 */
    float incidenceAngleYupCutoff;     /* +0xc8 */
    float bloomIntensityOffset;        /* +0xcc */
    int uvSelect;                      /* +0xd0 */

  public:
    unsigned materialFlags; /* +0xd4: 0x1000 scrolls by the frame's time (0xd4191c) */

  private:
    unsigned extStreamFlags; /* +0xd8 */
    int twoSidedFlip;        /* +0xdc */
    Float2 parallax;         /* +0xe0 */

  public:
    /* +0xf0: copied whole to +0x110 (0xc99eb1); an emitter's is 1 over its
     * keyframes and orientations, then the two (FUN_00e86d70) */
    Float4A texTilePan;
    Float4A detailTilePan; /* +0x100: copied whole to +0x120 (0xc99f1d) */
    /* +0x110, +0x120: the two copied, each size snapped down to the steps of
     * uvScrollSnap (FUN_00c99ea0) */
    Float4A snappedTilePan;       /* derived name */
    Float4A snappedDetailTilePan; /* derived name */
    Float4A uvScrollSpeed;        /* +0x130 */
    Float4A uvScrollSnap;         /* +0x140: read lane by lane (0xc99ec9 to 0xc99f35) */

  private:
    float detailBumpScale; /* +0x150 */
    int detailUvSelect;    /* +0x154 */

  public:
    int blendType;           /* +0x158: "None" 0 */
    int renderPass;          /* +0x15c: "Deferred" 0 to "Emissive" 4 */
    unsigned renderPriority; /* +0x160 */
    u32 shaderFlags;         /* +0x164: the `m` flags of its shaders' names (0xbc4efc) */

  private:
    int unknown168; /* +0x168 */

  public:
    /* +0x16c: the object's entry in the table at 0x593b140, 0xffffffff
     * while it has none (0xc9b684) */
    u32 number;

    /* +0x170: 1 from the constructor; the stages FUN_00bd53d0 gives the
     * textures below to, bit 0 stage 1, bit 1 stage 0 */
    unsigned customTextureUsage;
    u8 unknown174[0x4];
    /* +0x178: an array of vectors (emptied by the constructor with a block
     * alignment of 16); the destructor gives back only its block (0xc9b8fc) */
    Array01343a80<Float4A> customParamArray;
    Array01343a80<Ref00503fb0<Object016b9108>>
        customTextures; /* +0x190: "Texture", torn down by 0x134f620 */

  private:
    Weight00c9ac00 color2; /* +0x1a8 */
    Weight00c9ac00 color3; /* +0x1b0 */
    int unknown1b8;        /* +0x1b8 */

  public:
    Name customDefinition; /* +0x1bc */

  private:
    float wetSpecularIntensity; /* +0x1c0 */
    float wetRoughnessScale;    /* +0x1c4 */
    float wetBumpScale;         /* +0x1c8 */

  public:
    CompiledShader *compiled; /* +0x1d0: the shaders it was last drawn with (0xbc50b6) */

  private:
    Ref00503fb0<Object016b9108> reference1d8; /* +0x1d8 */

  public:
    /* +0x1e0: held as the writer while the object at +0x38 is replaced and
     * filled (0xd41ac9, 0xd41da6); zero from the constructor */
    ReadLock01331c10 objectLock; /* derived name */
    int connectedToBatch;        /* +0x1e4: 1 in the default one (0xc34aee) */
};

/* derived name: enters a material definition in the table below (called from
 * FUN_00c32940 for the default one, 0xc34afc, by leaf_00c99ea0.cpp and by
 * leaf_00d42170.cpp; not written). Its answer, not 0 where the object kept at
 * +0x38 is to be made again, is read at 0xd41b87 and 0xd41ef7 */
int FUN_00c99f90(Object016b8b70 *definition);

/* derived names: the table of 0x1000 objects by number at 0x593b140, its
 * count at 0x593b13c and its spin lock at 0x593b138; filled by FUN_00c99f90,
 * emptied by the destructor above, read by FUN_00c9aac0 */
extern Lock059458a4 D_593b138;            /* derived name */
extern u32 D_593b13c;                     /* derived name */
extern Object016b8b70 *D_593b140[0x1000]; /* derived name */

#endif
