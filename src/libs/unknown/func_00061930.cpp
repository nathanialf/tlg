/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The defaults: the sub steps' times first (their last two vectors are
 * written again by the step's settings, from the steps over the time),
 * then the step's settings, the velocity scale and its reciprocal. */
hknpSolverInfo::hknpSolverInfo()
{
    FUN_00061b30(0.5f, 0.9f);
    const Vec4 gravity = _mm_setr_ps(0.0f, -9.81f, 0.0f, 0.0f);
    FUN_00061be0(gravity, 0.1f, 0.016f, 4, 1);
    valueB0 = 0.1f;
    vector60 = _mm_set1_ps(327.67f);
    const Vec4 r = _mm_rcp_ps(vector60);
    invVector60 = _mm_mul_ps(r, _mm_sub_ps(_mm_load_ps(D_14b4380), _mm_mul_ps(r, vector60)));
    valueCC = 0;
}

void hknpSolverInfo::FUN_00061b30(float timeStep, float numSubSteps)
{
    this->timeStep = timeStep;
    halfTimeStep = timeStep * 0.5f;
    numSubStepsSplat = _mm_set1_ps(numSubSteps);
    const float halfSubStep = halfTimeStep / numSubSteps;
    const float subStep = timeStep / numSubSteps;
    const float invHalfSubStep = numSubSteps / halfTimeStep;
    const float invSubStep = numSubSteps / timeStep;
    value130 = invSubStep;
    value138 = invHalfSubStep;
    value134 = subStep;
    value13c = halfSubStep;
    vectorF0 = _mm_blend_ps(_mm_set1_ps(subStep), _mm_setzero_ps(), 8);
    vector100 = _mm_blend_ps(_mm_set1_ps(invSubStep), _mm_setzero_ps(), 8);
    vector110 = _mm_set1_ps(subStep * lane(vector50, 0));
    vector120 = _mm_set1_ps(-(halfSubStep * lane(vector50, 0)));
}

/* The step's settings (0x61be0): the times and the steps with their inverses,
 * the gravity over a sub step and over the step, the sub steps' last two
 * vectors, and the gravity's length, 9.81 for none. */
void hknpSolverInfo::FUN_00061be0(const Vec4 &gravity, float collisionTolerance, float deltaTime,
                                  int numSteps, int numMicroSteps) /* derived name */
{
    vector80 = _mm_set1_ps(collisionTolerance);
    const float steps = float(numSteps);
    const float microSteps = float(numMicroSteps);
    const float invMicroSteps = 1.0f / microSteps;
    const float invSteps = 1.0f / steps;
    this->numSteps = numSteps;
    invNumSteps = invSteps;
    this->numMicroSteps = numMicroSteps;
    invNumMicroSteps = invMicroSteps;
    this->deltaTime = deltaTime;
    vector20 = _mm_set1_ps(deltaTime);
    vector30 = _mm_set1_ps(1.0f / deltaTime);
    const float subStepDeltaTime = invNumSteps * deltaTime;
    vector40 = _mm_set1_ps(subStepDeltaTime);
    vector50 = _mm_mul_ps(vector30, simdFromFloat(float(this->numSteps)));
    vectorD0 = _mm_mul_ps(vector40, gravity);
    const Vec4 stepGravity = _mm_mul_ps(vector20, gravity);
    vectorE0 = _mm_blend_ps(stepGravity, length3(stepGravity), 8);
    vector110 = _mm_set1_ps(lane(vector50, 0) * value134);
    vector120 = _mm_set1_ps(-(lane(vector50, 0) * value13c));
    const Vec4 length = length3(gravity);
    /* The lane is read ahead of the choice: a first block that copied the 9.81
     * out would have the micro steps' division after the time's (0x61bfd). */
    const float lengthValue = _mm_cvtss_f32(length);
    gravityLength = _mm_ucomineq_ss(length, _mm_setzero_ps()) ? lengthValue : 9.81f;
}
