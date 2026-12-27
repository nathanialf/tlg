/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record01344560.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_pointthrough.h"

/* derived names throughout: an area of the array FUN_00a680d0 walks
 * (0x90-byte elements, `lea rsi, [rax+rax*8]; shl rsi, 4`): a square in the
 * plane of its transform's first and third axes, half a side from its
 * position, and a thickness. */
struct Area00a67e40 {
    Matrix01343890 frame; /* +0x0: its three axes, then its position */
    u8 pad40[0x40];
    float halfSize;  /* +0x80 */
    float thickness; /* +0x84 */
    u8 pad88[0x8];
};

static inline float size00a67e40(float a) /* derived name */
{
    return a > 0.0f ? a : -a;
}

static inline float widest00a67e40(float a, float b) /* derived name */
{
    return a > b ? a : b;
}

/* the box of an area: its four corners, then each side grown to at least
 * half the thickness */
// NONMATCHING: the statements are the base's; the first half's loads and products come in another order and take other registers (0xa67e7f to 0xa67fd5)
void FUN_00a67e40(Box00a67e40 *box, const Area00a67e40 *area) /* derived name */
{
    box->minimum = Float4A(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f);
    box->maximum = Float4A(-1000000000.0f, -1000000000.0f, -1000000000.0f, 1.0f);
    /* gathered in a box of its own and given back once: no store of the box stands between the
     * corners (0xa67e77 to 0xa67fa6), and its last lanes are not written again (0xa67faa to 0xa67fe8) */
    Box00a67e40 corners;
    corners.minimum = box->minimum;
    corners.maximum = box->maximum;
    const float side = area->halfSize;
    /* the four corners in turn round the square, on the area's own axes, each added
     * before the next is made (0xa67f04 to 0xa67f3c ahead of 0xa67f46) */
    const Float4A backRight(pointThrough(area->frame, Float4A(-side, 0.0f, side, 1.0f)));
    corners.add(backRight.x, backRight.y, backRight.z);
    const Float4A frontRight(pointThrough(area->frame, Float4A(side, 0.0f, side, 1.0f)));
    corners.add(frontRight.x, frontRight.y, frontRight.z);
    const Float4A frontLeft(pointThrough(area->frame, Float4A(side, 0.0f, -side, 1.0f)));
    corners.add(frontLeft.x, frontLeft.y, frontLeft.z);
    const Float4A backLeft(pointThrough(area->frame, Float4A(-side, 0.0f, -side, 1.0f)));
    corners.add(backLeft.x, backLeft.y, backLeft.z);
    box->minimum.x = corners.minimum.x;
    box->minimum.y = corners.minimum.y;
    box->minimum.z = corners.minimum.z;
    box->maximum.x = corners.maximum.x;
    box->maximum.y = corners.maximum.y;
    box->maximum.z = corners.maximum.z;
    if (area->thickness <= 0.0f)
        return;
    float r = area->thickness * 0.5f;
    float sx = box->maximum.x - box->minimum.x;
    float sy = box->maximum.y - box->minimum.y;
    float sz = box->maximum.z - box->minimum.z;
    /* the three widths, what each side lacks of its own, then the sizes of those (0xa68016 to
     * 0xa6801e, 0xa68022 to 0xa6802e, 0xa68032 to 0xa6805d) */
    const float wx = widest00a67e40(sx, r);
    const float wy = widest00a67e40(sy, r);
    const float wz = widest00a67e40(sz, r);
    const float dx = wx - sx;
    const float dy = wy - sy;
    const float dz = wz - sz;
    const float gx = size00a67e40(dx);
    const float gy = size00a67e40(dy);
    const float gz = size00a67e40(dz);
    box->add(box->maximum.x + gx, box->maximum.y + gy, box->maximum.z + gz);
    box->add(box->minimum.x - gx, box->minimum.y - gy, box->minimum.z - gz);
}

/* derived names: what of the areas is drawn, and for which of them. 0x68
 * bytes: Object016ac7c8 holds two (+0x4278 and +0x42f0, each behind the
 * pointer to its areas' owner); its constructor clears the ten pointers and
 * the last word and sets the five indices to -1 (0x707fc4 to 0x707ffc). A
 * pointer is the component the draw goes to, null for no draw (set by the
 * bits of a word, 0x74180c to 0x741837). */
struct AreaDraws00a680d0 {
    const void *unknown0; /* +0x0 */
    const void *unknown8[4];
    const void *areas; /* +0x28 */
    const void *unknown30;
    const void *bounds; /* +0x38 */
    const void *links;  /* +0x40 */
    const void *unknown48;
    int unknown50;
    int linkIndex; /* +0x54: the one link drawn, -1 for none */
    int unknown58;
    int areaIndex; /* +0x5c: the one area the bounds hold, -1 for all */
    int unknown60;
    int unknown64;
};

/* a link between areas; its size is not seen in FUN_00a680d0, which reads the
 * array's count alone */
struct Link00a680d0 {
    int unknown0;
};

/* 0x1c bytes (`imul rdi, rsi, 0x1c`), the first word 0 for one not used */
struct LinkEnd00a680d0 {
    int used;
    int unknown4[6];
};

/* the areas' debug draws, empty in the retail build: the areas, the box that
 * holds them, and the one link chosen when the used ends are not two for each
 * area */
void FUN_00a680d0(const Array05943280<Area00a67e40> &areas,
                  const Array05943280<Link00a680d0> &links,
                  const Array05943280<LinkEnd00a680d0> &ends,
                  const AreaDraws00a680d0 *draws) /* derived name */
{
    if (!draws)
        return;
    if (draws->areas) {
        for (unsigned i = 0; i < areas.size(); i++) {
            /* a test stood ahead of the draw: the base keeps the loop as an
             * empty count (0xa68114 to 0xa68124). Which test is inferred: the
             * bounds' own below (0xa68180 to 0xa6818a) */
            if (draws->areaIndex < 0 || (int)i == draws->areaIndex)
                debugDrawObject(&areas.at(i));
        }
    }
    if (draws->bounds) {
        Box00a67e40 bounds;
        bounds.minimum = Float4A(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f);
        bounds.maximum = Float4A(-1000000000.0f, -1000000000.0f, -1000000000.0f, 1.0f);
        for (unsigned i = 0; i < areas.size(); i++) {
            if (draws->areaIndex < 0 || (int)i == draws->areaIndex) {
                Box00a67e40 box;
                FUN_00a67e40(&box, &areas.at(i));
                bounds.add(box);
            }
        }
        /* the box shown by its centre and its size. INFERRED: the base keeps the six lanes apart
         * (0xa68154 to 0xa6816d), so the draws took values made from them, not the two corners */
        debugDrawVector(Float4A((bounds.minimum.x + bounds.maximum.x) * 0.5f,
                                (bounds.minimum.y + bounds.maximum.y) * 0.5f,
                                (bounds.minimum.z + bounds.maximum.z) * 0.5f, 1.0f));
        debugDrawVector(Float4A(bounds.maximum.x - bounds.minimum.x,
                                bounds.maximum.y - bounds.minimum.y,
                                bounds.maximum.z - bounds.minimum.z, 0.0f));
    }
    if (draws->links) {
        unsigned used = 0;
        for (unsigned i = 0; i < ends.size(); i++) {
            if (ends.at(i).used)
                used++;
        }
        if (used != areas.size() * 2) {
            /* read once, ahead of the loop: in a register before its test (0xa68259, 0xa6825c) */
            int linkIndex = draws->linkIndex;
            if (links.size() == 0)
                return;
            for (unsigned i = 0; i < links.size(); i++) {
                /* no link is drawn (0xa6825c to 0xa6825e) */
                if (linkIndex < 0)
                    return;
                if ((int)i == linkIndex)
                    debugDrawObject(&links.at(i));
            }
        }
    }
}
