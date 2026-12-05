/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived names: a convex polygon of at most twelve points (three floats
 * each) cut by a vertical plane: each point's signed distance a x + b z + c
 * taken into a local array of twelve, then each edge walked from the last
 * point round: where the edge crosses the plane the crossing point is
 * written, and each point on the kept side (distance not negative) is
 * written after it; the count written is returned. Called from
 * FUN_00b2e380, where the voxel grid's triangle filling that uses it is
 * inlined. All names derived. */
int FUN_00b37b40(const float *input, int count, float *output, float a, float b,
                 float c) /* derived name */
{
    float distance[12];
    for (int i = 0; i < count; ++i)
        distance[i] = a * input[i * 3 + 0] + b * input[i * 3 + 2] + c;

    int written = 0;
    for (int i = 0, previous = count - 1; i < count; previous = i, ++i) {
        const bool previousKept = distance[previous] >= 0;
        const bool kept = distance[i] >= 0;
        if (previousKept != kept) {
            const float t = distance[previous] / (distance[previous] - distance[i]);
            output[written * 3 + 0] =
                input[previous * 3 + 0] + (input[i * 3 + 0] - input[previous * 3 + 0]) * t;
            output[written * 3 + 1] =
                input[previous * 3 + 1] + (input[i * 3 + 1] - input[previous * 3 + 1]) * t;
            output[written * 3 + 2] =
                input[previous * 3 + 2] + (input[i * 3 + 2] - input[previous * 3 + 2]) * t;
            written++;
        }
        if (kept) {
            output[written * 3 + 0] = input[i * 3 + 0];
            output[written * 3 + 1] = input[i * 3 + 1];
            output[written * 3 + 2] = input[i * 3 + 2];
            written++;
        }
    }
    return written;
}
