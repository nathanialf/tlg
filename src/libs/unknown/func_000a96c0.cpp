/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The penetration query's polytope face as the horizon walk reads it
 * (Face000a9cf0's layout, with what tlg_lib_unknown.h keeps as unknown
 * bytes: each edge's twin at +0x10 and the face behind the twin at +0x18,
 * the walk's mark at +0x74). derived names. */
struct HorizonFace000a96c0 /* derived name */
{
    struct Edge;

    /* A support point (SupportPoint000a8ef0's layout) with the horizon
     * edge that leaves it in its last eight bytes. */
    struct Vertex {
        Vec4 difference;   /* derived name */
        Vec4 vertexB;      /* derived name */
        Vec4 vertexA;      /* derived name */
        Edge *horizonEdge; /* derived name */
    };

    struct Edge {
        Vertex *vertex; /* derived name */
        u8 unknown8[8];
        Edge *twin;                /* derived name */
        HorizonFace000a96c0 *face; /* derived name */
    };

    enum Mark { UNVISITED = 0, VISIBLE = 1, HORIZON = 2, DEGENERATE = 4 }; /* derived names */

    Vec4 normal;    /* derived name */
    Edge edges[3];  /* derived name */
    float distance; /* derived name */
    int mark;       /* derived name */
};

/* What the walk shares (derived names): the nearest distance at or below the
 * point, the nearest above it, and the faces it has marked (at most 100;
 * the query FUN_000a6e30 keeps it on its stack with 1e-7 and HK_REAL_MAX). */
struct HorizonWalk000a96c0 /* derived name */
{
    float below; /* derived name */
    float above; /* derived name */
    u8 unknown8[4];
    int numFaces; /* derived name */
    u8 unknown10[0xde0 - 0x10];
    HorizonFace000a96c0 *faces[100]; /* derived name */
};

/* derived name: from a face the point sees, its three neighbours: each
 * unvisited one is measured against the point and marked visible (walked in
 * turn), on the horizon (its twin edge kept, counted and hung on its
 * vertex) or degenerate (the walk stops, 2); the face is then taken out of
 * the polytope (its distance HK_REAL_MAX) and kept in the walk's list, 2
 * when that is full. */
int FUN_000a96c0(HorizonWalk000a96c0 *walk, HorizonFace000a96c0 *face, const Vec4 &point,
                 int *numHorizonEdges, HorizonFace000a96c0::Edge **lastHorizonEdge)
{
    int result = 0;
    for (int i = 0; i < 3; i++) {
        HorizonFace000a96c0::Edge *twin = face->edges[i].twin;
        HorizonFace000a96c0 *neighbour = twin->face;
        int mark = neighbour->mark;
        if (mark == HorizonFace000a96c0::UNVISITED) {
            float d =
                _mm_cvtss_f32(_mm_dp_ps(_mm_sub_ps(point, neighbour->edges[0].vertex->difference),
                                        neighbour->normal, 0x7f));
            if (d > walk->below) {
                mark = HorizonFace000a96c0::VISIBLE;
                if (d < walk->above) {
                    walk->above = d;
                }
            } else {
                d += 1e-7f;
                mark = HorizonFace000a96c0::HORIZON;
                if (d > walk->below) {
                    walk->below = d;
                }
            }
            const int newMark =
                walk->below < walk->above ? mark : int(HorizonFace000a96c0::DEGENERATE);
            neighbour->mark = newMark;
            if (newMark == HorizonFace000a96c0::DEGENERATE) {
                result = 2;
                break;
            }
            if (newMark == HorizonFace000a96c0::VISIBLE) {
                result = FUN_000a96c0(walk, neighbour, point, numHorizonEdges, lastHorizonEdge);
                if (result == 2) {
                    break;
                }
                continue;
            }
        }
        if (mark == HorizonFace000a96c0::HORIZON) {
            twin->vertex->horizonEdge = twin;
            ++*numHorizonEdges;
            *lastHorizonEdge = twin;
        }
    }
    face->distance = HK_REAL_MAX;
    if (walk->numFaces < 100) {
        walk->faces[walk->numFaces] = face;
        walk->numFaces++;
        return result;
    }
    return 2;
}
