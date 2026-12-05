/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived names: the value of merging two polygons of a mesh build: the
 * squared length (in x and z) of the edge they share when the merged polygon
 * stays convex and within six vertices, -1 otherwise; the shared edge's
 * index in each returned through the last two arguments. The count 0xffff
 * marks a polygon's unused entries. Its one caller is FUN_00b27350 (the
 * rest of its unit inlined there), which builds polygons of six vertices,
 * so the executable's copy takes no vertex count. */
static const unsigned short kUnused = 0xffff; /* derived name */
static const int kMaxVertices = 6;            /* derived name */

static int vertexCount(const unsigned short *polygon, const int capacity) /* derived name */
{
    for (int i = 0; i < capacity; ++i)
        if (polygon[i] == kUnused)
            return i;
    return capacity;
}

template <class T> inline void exchange(T &a, T &b) /* derived name */
{
    T t = a;
    a = b;
    b = t;
}

/* derived name: c lies strictly to the left of the edge a to b, in x and z */
inline bool turnsLeft(const unsigned short *a, const unsigned short *b,
                      const unsigned short *c) /* derived name */
{
    return ((int)b[0] - (int)a[0]) * ((int)c[2] - (int)a[2]) -
               ((int)c[0] - (int)a[0]) * ((int)b[2] - (int)a[2]) <
           0;
}

int FUN_00b2d870(unsigned short *first, unsigned short *second, const unsigned short *points,
                 int &edgeA, int &edgeB) /* derived name */
{
    const int capacity = kMaxVertices;
    const int countA = vertexCount(first, capacity);
    const int countB = vertexCount(second, capacity);

    if (countA + countB - 2 > capacity)
        return -1;

    edgeA = -1;
    edgeB = -1;

    for (int i = 0; i < countA; ++i) {
        unsigned short a0 = first[i];
        unsigned short a1 = first[(i + 1) % countA];
        if (a0 > a1)
            exchange(a0, a1);
        for (int j = 0; j < countB; ++j) {
            unsigned short b0 = second[j];
            unsigned short b1 = second[(j + 1) % countB];
            if (b0 > b1)
                exchange(b0, b1);
            if (a0 == b0 && a1 == b1) {
                edgeA = i;
                edgeB = j;
                break;
            }
        }
    }

    if (edgeA == -1 || edgeB == -1)
        return -1;

    unsigned short p, q, r;

    p = first[(edgeA + countA - 1) % countA];
    q = first[edgeA];
    r = second[(edgeB + 2) % countB];
    if (!turnsLeft(&points[p * 3], &points[q * 3], &points[r * 3]))
        return -1;

    p = second[(edgeB + countB - 1) % countB];
    q = second[edgeB];
    r = first[(edgeA + 2) % countA];
    if (!turnsLeft(&points[p * 3], &points[q * 3], &points[r * 3]))
        return -1;

    p = first[edgeA];
    q = first[(edgeA + 1) % countA];

    int dx = (int)points[p * 3 + 0] - (int)points[q * 3 + 0];
    int dz = (int)points[p * 3 + 2] - (int)points[q * 3 + 2];

    return dx * dx + dz * dz;
}
