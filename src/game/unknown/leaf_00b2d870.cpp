/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* Recast's getPolyMergeValue (RecastMesh.cpp): the squared length of the edge
 * two polygons share when merging them keeps the result convex and within six
 * vertices, -1 otherwise. The executable's copy takes no vertex count: its one
 * caller, rcBuildPolyMesh (FUN_00b27350, the rest of the unit inlined), builds
 * polygons of six vertices, the count 0xffff marking a polygon's unused
 * entries. */
static const unsigned short RC_MESH_NULL_IDX = 0xffff;
static const int kPolyVertices = 6; /* derived name */

static int countPolyVerts(const unsigned short *p, const int nvp)
{
    for (int i = 0; i < nvp; ++i)
        if (p[i] == RC_MESH_NULL_IDX)
            return i;
    return nvp;
}

template <class T> inline void rcSwap(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}

inline bool uleft(const unsigned short *a, const unsigned short *b, const unsigned short *c)
{
    return ((int)b[0] - (int)a[0]) * ((int)c[2] - (int)a[2]) -
               ((int)c[0] - (int)a[0]) * ((int)b[2] - (int)a[2]) <
           0;
}

int FUN_00b2d870(unsigned short *pa, unsigned short *pb, const unsigned short *verts, int &ea,
                 int &eb) /* derived name */
{
    const int nvp = kPolyVertices;
    const int na = countPolyVerts(pa, nvp);
    const int nb = countPolyVerts(pb, nvp);

    // If the merged polygon would be too big, do not merge.
    if (na + nb - 2 > nvp)
        return -1;

    // Check if the polygons share an edge.
    ea = -1;
    eb = -1;

    for (int i = 0; i < na; ++i) {
        unsigned short va0 = pa[i];
        unsigned short va1 = pa[(i + 1) % na];
        if (va0 > va1)
            rcSwap(va0, va1);
        for (int j = 0; j < nb; ++j) {
            unsigned short vb0 = pb[j];
            unsigned short vb1 = pb[(j + 1) % nb];
            if (vb0 > vb1)
                rcSwap(vb0, vb1);
            if (va0 == vb0 && va1 == vb1) {
                ea = i;
                eb = j;
                break;
            }
        }
    }

    // No common edge, cannot merge.
    if (ea == -1 || eb == -1)
        return -1;

    // Check to see if the merged polygon would be convex.
    unsigned short va, vb, vc;

    va = pa[(ea + na - 1) % na];
    vb = pa[ea];
    vc = pb[(eb + 2) % nb];
    if (!uleft(&verts[va * 3], &verts[vb * 3], &verts[vc * 3]))
        return -1;

    va = pb[(eb + nb - 1) % nb];
    vb = pb[eb];
    vc = pa[(ea + 2) % na];
    if (!uleft(&verts[va * 3], &verts[vb * 3], &verts[vc * 3]))
        return -1;

    va = pa[ea];
    vb = pa[(ea + 1) % na];

    int dx = (int)verts[va * 3 + 0] - (int)verts[vb * 3 + 0];
    int dy = (int)verts[va * 3 + 2] - (int)verts[vb * 3 + 2];

    return dx * dx + dy * dy;
}
