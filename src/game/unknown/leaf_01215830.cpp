/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* FUN_01215830's text again (leaf_00f526f0.cpp): the base's copy at
 * 0x1215830, called by FUN_012144a0 (leaf_012144a0.cpp). derived names:
 * whether the point lies inside the triangle (a, b, c). */
// NONMATCHING: 86/88, same size (round 1814C), the same as FUN_00f526f0: its note holds the divergence.
int FUN_01215830(float px, float py, float pz, float ax, float ay, float az, float bx, float by,
                 float bz, float cx, float cy, float cz) /* derived name */
{
    const float ux = cx - ax;
    const float uy = cy - ay;
    const float uz = cz - az;
    const float vx = bx - ax;
    const float vy = by - ay;
    const float vz = bz - az;
    const float wx = px - ax;
    const float wy = py - ay;
    const float wz = pz - az;
    const float nx = vy * uz - vz * uy;
    const float ny = vz * ux - vx * uz;
    const float nz = vx * uy - vy * ux;
    const float rx = ny * vz - nz * vy;
    const float ry = nz * vx - nx * vz;
    const float rz = nx * vy - ny * vx;
    const float qx = ny * uz - nz * uy;
    const float qy = nz * ux - nx * uz;
    const float qz = nx * uy - ny * ux;
    const float s = (qx * wx + qy * wy + qz * wz) / (qx * vx + qy * vy + qz * vz);
    const float t = (rx * wx + ry * wy + rz * wz) / (rx * ux + ry * uy + rz * uz);
    if (s < 0.0f || s > 1.0f || t < 0.0f || t > 1.0f || s + t > 1.0f)
        return 0;
    return 1;
}
