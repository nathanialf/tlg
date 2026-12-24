/* What the reflection of hknpCharacterRigidBodyCinfo (0x361e0) is generated
 * from beside tlg_hk_reflect.h. */
#pragma once

#include "tlg_hk_reflect.h"

/* A member's description, one string (its class's name is a string of the
 * executable; its hkClass is 0x57b8910). */
struct hkDescriptionAttribute {
    const char *string; /* derived name */
};

/* hknpCharacterRigidBodyCinfo's member defaults (its hkClass's, at
 * 0x14b93e8): the offsets of its eighteen members' values, -1 for none and
 * -2 for zero, then the values. The rows are generated from the executable
 * (D18). derived name. */
struct hknpCharacterRigidBodyCinfoDefaults /* derived name */
{
    int defaultOffsets[18];
    float mass;
    float weldingTolerance;
    u8 additionMode;
    u8 activationMode;
    float maxSlope;
    float maxForce;
    float maxSpeedForSimplexSolver;
    float supportDistance;
};
