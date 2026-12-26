/* The file's name is derived. Its home is inferred, not witnessed: the sums'
 * order in FUN_00eb6be0 shows a unit built without -ffast-math, which this
 * directory's units are. */
#include "tlg_game_direction.h"
#include "tlg_game_distance.h"
#include "tlg_math.h"

/* derived name: the distance between two places. It stands in line at two
 * places of FUN_00eb6be0 (0xeb8c5b to 0xeb8cd9, 0xeb8c52 to 0xeb8d15), which
 * reads the point's floats as words (0xeb8c33, 0xeb8c4e, 0xeb8c57) and makes
 * its two sums whole ahead of the subtractions: the places are handed over by
 * value to a body of another unit. Main's distanceBetween() takes them by
 * reference and leaves neither mark. The unit is one built without -ffast-math: the present
 * distance adds y and z, then x (0xeb8c91, 0xeb8c95), the later one x and z,
 * then y (0xeb8cb1, 0xeb8ce5): the code generator's two readings of one sum
 * that stands in the text's order, x first, as FUN_00f0de80's sums stand */
float pointDistance(Float4A from, Float4A to)
{
    const Float4A way = from - to;
    return sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
}

/* derived name: the product of two vectors, their w left out. It stands in
 * line at three places of FUN_00eb6be0: a way by a direction (0xeb9813,
 * 0xeb982e, 0xeb983e), the way by itself (0xeb9817, 0xeb9832, 0xeb9842) and
 * the direction by itself (0xeb9821, 0xeb983a, 0xeb9846); the direction's
 * lanes are read as words (0xeb9801, 0xeb9809, 0xeb981b), as the point's are
 * above: a copy handed over by value */
float dotProduct(Float4A a, Float4A b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
