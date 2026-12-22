/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b87c8.h"

/* derived name: no turn, the unit's own constant: copied lane by lane */
static const Float4Data ROTATION_NONE = {0.0f, 0.0f, 0.0f, 1.0f};

/* derived name: a box's low and high corners taken out to a point (the
 * light's bounds take in two in turn, 0xc7faba to 0xc7fb1f) */
static inline void growBox(Float4A &low, Float4A &high, const Float4A &point)
{
    const float minX = low.x < point.x ? low.x : point.x;
    const float minY = low.y < point.y ? low.y : point.y;
    const float minZ = low.z < point.z ? low.z : point.z;
    low.x = minX;
    low.y = minY;
    low.z = minZ;
    const float maxX = high.x > point.x ? high.x : point.x;
    const float maxY = high.y > point.y ? high.y : point.y;
    const float maxZ = high.z > point.z ? high.z : point.z;
    high.x = maxX;
    high.y = maxY;
    high.z = maxZ;
}

/* Light's defaults (0xc7f410): the settings, the textures the game holds
 * for lights without their own, and local bounds that take in everything */
// NONMATCHING: equal in a mini; not claimed while the array's element class is not settled: the textures are
// references of the root class here, and FUN_00c81810 resizes an array of a class of its own.
Object016b87c8::Object016b87c8(const Name &name) : Object016b85e0(name), unknown238(0)
{
    color = Value0134a530();
    lightType = 0;
    lightFlags = 0;
    priority = 0;
    backlightIntensity = 1.0f;
    specularIntensity = 1.0f;
    attenRadius = 10.0f;
    attenRadiusMin = 0.001f;
    attenMultiplier = 2.0f;
    shadowBias = 0.001f;
    unknown268 = 1.0f;
    spotTheta = -1.0f;
    spotPhi = 90.0f;
    spotPhiFalloff = 0.66f;
    shaftColor = Value0134a530();
    held300.set(D_5938c40->unknown38->unknown30);
    shaftAttenRadius = 100.0f;
    shaftRootFalloff = 1.0f;
    shaftDirectionAtten = 0.0f;
    shaftProximityAtten = 1.0f;
    held378.set(D_5938c40->unknown38->unknown30);
    FUN_00c81810(reinterpret_cast<Array05943280<Ref00503fb0<Counted00c81810>> *>(&textures));
    textures[0] = held378;
    textures[1].set(D_5938c40->unknown38->unknown38);
    textures[2].set(D_5938c40->unknown38->unknown38);
    textures[3].set(D_5938c40->unknown38->unknown30);
    unknown3a8 = -1;
    unknown3b4 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    pointCapNum = 0;
    pointCapOp = 0;
    pointCapRotation = Rotation(ROTATION_NONE);
    unknown290 = Rotation(ROTATION_NONE);
    pointCapRotation2 = Rotation(ROTATION_NONE);
    unknown2c0 = Rotation(ROTATION_NONE);
    pointCapLength = Float4A(-1.0f, 0.0f, 0.0f, 0.0f);
    pointCapLength2 = Float4A(-1.0f, 0.0f, 0.0f, 0.0f);
    pointCapMinIntensity = 0.0f;
    unknown310 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknown320 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknown330 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknown340 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknown350 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    causticsMaskOffset.x = 0.0f;
    causticsMaskOffset.y = 0.0f;
    causticsMaskScale = 1.0f;
    distanceFade.x = 0.0f;
    distanceFade.y = 1.0f;
    sunIndex = 0;
    spotLightShadowScale = 1.0f;
    growBox(localMin, localMax, Float4A(1e9f, 1e9f, 1e9f, 1.0f));
    growBox(localMin, localMax, Float4A(-1e9f, -1e9f, -1e9f, 1.0f));
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor FUN_00c55550 runs as a tail call. FUN_00c7fdd0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b87c8::~Object016b87c8() {}
