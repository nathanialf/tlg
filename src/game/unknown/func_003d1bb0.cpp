/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_distancexz.h"
#include "tlg_game_float4a_sums.h"
#include "tlg_game_ground003cc8f0.h"
#include "tlg_game_heading.h"
#include "tlg_game_name.h"
#include "tlg_game_object0134b370.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b2388.h"
#include "tlg_game_query003c8210.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: FUN_003d1bb0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_156814d[17];
extern const char D_15ca420[7];

Name D_57d1bf0(D_15ca420, false);
/* derived name: a vector of the file's own (pool 0x152b810) */
static const Vector4 D_57d1c00(0.01f, 1e+01f, 0.01f, 1.0f);
Name D_57d1ad0(D_156814d);

/* derived names: the script's "CondorCalcPathRest" (FUN_0031d110): where the
 * condor's path, followed from its current point, crosses the ring round its
 * approach data's place, and what is left of the way. The path is walked two
 * points at a time towards the query's end; a step that comes inside the
 * outer or the inner radius gives the crossing, taken when it lies within the
 * destination's angle and either inside the ring's limit or, less than 2
 * outside it, with a later point of the path in the ring. Without a crossing
 * the way goes on from the path's end to the destination over the navigation
 * mesh, and the angle is the one between the path's end and that way's start.
 * With the query's fourth argument, or bit 5 of "dispFlags", the points and
 * the answers are recorded in the generator. */
// NONMATCHING: before its last change 27/1422 instructions in place, 7347 of 7126 bytes,
// 648 equal when aligned; the first unequal one is at 0x3c821d, the frame. It reads
// this file's VECTOR_EPSILON and VECTOR_ONE (0x57d1ab0, 0x57d1ac0).
void FUN_003c8210(Holder00301740 *generator, Object016a8430 *condor,
                  Query003c8210 *query) /* derived name */
{
    Object016ab1d8 *path = query->path;
    const Object016b2388 *approach = condor->approachData128.get();
    const Float4A position = approach->pos;
    const float x = approach->destination.x - position.x;
    const float y = approach->destination.y - position.y;
    const float z = approach->destination.z - position.z;
    const float destinationDistance = sqrtf(x * x + y * y + z * z);
    const float middle = (approach->maxRadius - approach->radius) * 0.35f + approach->radius;
    const float outer = destinationDistance < middle ? destinationDistance : middle;
    const float half = (approach->radius - approach->minRadius) * 0.5f + approach->minRadius;
    const float inner = half > 2.0f ? half : 2.0f;
    const bool recorded = query->unknownc != 0 || (generator->flags & 0x20) != 0;
    if (recorded) {
        generator->recorder.points.removeAll();
        generator->recorder.foundCross = 0;
        generator->recorder.restLen = 0.0f;
    }
    int foundCross = 0;
    Float4A crossPos;
    Float4A approachDir(0.0f, 0.0f, 0.0f, 0.0f);
    float connectAngle = 0.0f;
    float restLen = 0.0f;
    if (approach) {
        PathPoint0051b980 *point = path->unknown270;
        if (point) {
            const float fromRing = distanceXZ(condor->pos, position) - approach->radius;
            int inside = fromRing < 0.0f;
            if (fromRing > -1.0f && fromRing < 0.0f && (condor->approachFlags & 8)) {
                inside = 0;
                float back = 0.0f;
                while (point->previous8) {
                    point = static_cast<PathPoint0051b980 *>(point->previous8);
                    back += point->length10;
                    if (back >= 1.0f)
                        break;
                }
            }
            if (recorded && point) {
                const Record003d1d90 record = {point->point, point->direction30, 0};
                generator->recorder.points.push(record);
            }
            if (outer > 0.0f) {
                for (;;) {
                    PathPoint0051b980 *next = static_cast<PathPoint0051b980 *>(
                        query->unknown8 ? point->next0 : point->previous8);
                    if (!next)
                        break;
                    float step = (query->unknown8 ? point : next)->length10;
                    if (query->unknown8 ? next->next0 : next->previous8) {
                        if (query->unknown8) {
                            step += next->length10;
                            next = static_cast<PathPoint0051b980 *>(next->next0);
                        } else {
                            next = static_cast<PathPoint0051b980 *>(next->previous8);
                            step += next->length10;
                        }
                    }
                    const bool turned = inside && !query->unknown8;
                    const Float4A from = (turned ? next : point)->point;
                    const Float4A to = (turned ? point : next)->point;
                    if (recorded) {
                        const Record003d1d90 record = {next->point, next->direction30, 0};
                        generator->recorder.points.push(record);
                    }
                    const float fromX = from.x - position.x;
                    const float fromZ = from.z - position.z;
                    const float fromSquared = fromX * fromX + fromZ * fromZ;
                    const float fromDistance = sqrtf(fromSquared);
                    const float toDistance = distanceXZ(to, position);
                    const bool outerMet = fromDistance >= outer && toDistance <= outer;
                    const bool innerMet = fromDistance >= inner && toDistance <= inner;
                    if (outerMet || innerMet) {
                        const Float4A way =
                            normalized(Float4A(from.x - to.x, 0.0f, from.z - to.z, from.w));
                        const float along = way.x * fromX + way.z * fromZ;
                        const float met = outerMet ? outer : inner;
                        const float under = along * along - fromSquared + met * met;
                        const float reached = along - sqrtf(0.0f > under ? 0.0f : under);
                        Float4A place(from.x - way.x * reached, from.y - way.y * reached,
                                      from.z - way.z * reached, from.w);
                        const Float4A destinationDir = approach->destinationDir;
                        const Float4A away = levelDirection(
                            Float4A(place.x - position.x, 0.0f, place.z - position.z, place.w));
                        float limit;
                        float angle;
                        if (approach->name98.index != 0 && approach->name9c.index == 0) {
                            limit = approach->maxRadius;
                            angle = approach->centerAngle * (3.14159265f / 360.0f);
                        } else {
                            limit = approach->radius + 0.5f;
                            angle = 3.14159265f / 6.0f;
                        }
                        if (recorded)
                            generator->recorder.points.at(generator->recorder.points.size() - 1)
                                .unknown20 |= 1;
                        const float cosine =
                            -(destinationDir.x * away.x) - destinationDir.z * away.z;
                        if (acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) <
                            angle) {
                            if (recorded)
                                generator->recorder.points.at(generator->recorder.points.size() - 1)
                                    .unknown20 |= 2;
                            const float centreX = position.x - place.x;
                            const float centreZ = position.z - place.z;
                            const float centreSquared = centreX * centreX + centreZ * centreZ;
                            const float centreDistance = sqrtf(centreSquared);
                            int taken = centreDistance < limit;
                            Float4A direction = way * -1.0f;
                            Object0134b370 route(place, approach->pos, 0);
                            route.unknown50 = Float4A(0.1f, 10.0f, 0.1f, 1.0f);
                            route.unknown60 = Float4A(0.1f, 10.0f, 0.1f, 1.0f);
                            FUN_00912740(condor->navmesh.get(), &route);
                            if (centreDistance - limit < 2.0f && centreDistance >= limit) {
                                const float nearest = approach->minRadius;
                                const Float4A centreDir =
                                    levelDirection(Float4A(centreX, 0.0f, centreZ, position.w));
                                const float startX = place.x;
                                const float startZ = place.z;
                                PathPoint0051b980 *at = point;
                                while (at) {
                                    at = static_cast<PathPoint0051b980 *>(
                                        query->unknown8 ? at->next0 : at->previous8);
                                    if (!at)
                                        break;
                                    const float distance = distanceXZ(position, at->point);
                                    if ((distance > nearest && distance < approach->maxRadius) ||
                                        distance <= approach->radius) {
                                        if (distance > nearest && distance < approach->maxRadius) {
                                            place = at->point;
                                            direction = at->direction30;
                                            taken = 1;
                                        } else if (distance <= approach->radius) {
                                            const float less = approach->radius - distance;
                                            place = Float4A(at->point.x - at->direction30.x * less,
                                                            at->point.y - at->direction30.y * less,
                                                            at->point.z - at->direction30.z * less,
                                                            at->point.w);
                                            direction = at->direction30;
                                            taken = 1;
                                        }
                                        break;
                                    }
                                    if (centreDir.x * (at->point.x - startX) +
                                            centreDir.z * (at->point.z - startZ) >
                                        centreDistance - nearest)
                                        break;
                                }
                            }
                            if (taken) {
                                foundCross = 1;
                                crossPos = place;
                                approachDir = direction;
                                restLen += reached;
                            }
                            break;
                        }
                    }
                    if (!point)
                        break;
                    restLen += step;
                    point = next;
                }
            }
        }
        if (!foundCross) {
            float offset;
            const Float4A end =
                query->unknown8
                    ? Float4A(FUN_0051e210(path, path->pointAtLength(path->FrontLen, offset),
                                           offset, path->FrontLen >= 0.0f)
                                  .point)
                    : Float4A(FUN_0051e210(path, path->pointAtLength(-path->BackLen, offset),
                                           offset, -path->BackLen >= 0.0f)
                                  .point);
            const Float4A towards =
                query->unknown8 ? FUN_0051e210(path, path->pointAtLength(path->FrontLen, offset),
                                               offset, path->FrontLen >= 0.0f)
                                      .direction30
                                : FUN_0051e210(path, path->pointAtLength(-path->BackLen, offset),
                                               offset, -path->BackLen >= 0.0f)
                                      .direction30;
            Object0134b370 route(end, approach->destination, 0);
            FUN_00912740(condor->navmesh.get(), &route);
            /* set behind the search here (0x3c8d95 behind the call at
             * 0x3c8d90), ahead of it above */
            route.unknown50 = Float4A(0.1f, 10.0f, 0.1f, 1.0f);
            route.unknown60 = Float4A(0.1f, 10.0f, 0.1f, 1.0f);
            float routeLength = 0.0f;
            const Float4A none(0.0f, 0.0f, 0.0f, 0.0f);
            if (route.unknownF0Value() == route.unknownF4Value()) {
                const Float4A &first = route.unknown10;
                const Float4A &second = route.unknown20;
                const Float4A way =
                    normalized(Float4A(second.x - first.x, 0.0f, second.z - first.z, second.w));
                approachDir = Float4A(way.x, way.y, way.z, second.w);
                const float cosine = dotProductXYZ(towards, approachDir);
                connectAngle =
                    acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f;
                routeLength = distanceXZ(second, first);
                if (recorded) {
                    Record003d1d90 record;
                    record.unknown0.x = first.x;
                    record.unknown0.y = first.y;
                    record.unknown0.z = first.z;
                    record.unknown0.w = first.w;
                    record.unknown10 = none;
                    record.unknown20 = 0;
                    generator->recorder.points.push(record);
                    Record003d1d90 last;
                    last.unknown0.x = second.x;
                    last.unknown0.y = second.y;
                    last.unknown0.z = second.z;
                    last.unknown0.w = second.w;
                    last.unknown10 = none;
                    last.unknown20 = 0;
                    generator->recorder.points.push(last);
                }
            } else {
                const Array01343a80<Vec4> &points = route.points();
                const int count = points.size();
                for (int i = 0; i < count - 1; ++i) {
                    const Vec4 &at = points.at(i);
                    const float atX = lane(at, 0);
                    const float atZ = lane(at, 2);
                    const float x = lane(points.at(i + 1), 0) - atX;
                    const float z = lane(points.at(i + 1), 2) - atZ;
                    routeLength += sqrtf(x * x + z * z);
                    if (recorded) {
                        Record003d1d90 record;
                        record.unknown0.x = atX;
                        record.unknown0.y = lane(at, 1);
                        record.unknown0.z = atZ;
                        record.unknown0.w = lane(at, 3);
                        record.unknown10 = none;
                        record.unknown20 = 0;
                        generator->recorder.points.push(record);
                    }
                }
                if (points.size() > 1) {
                    const Vec4 &last = points.at(points.size() - 1);
                    const Vec4 &before = points.at(points.size() - 2);
                    const Float4A way =
                        normalized(Float4A(lane(last, 0) - lane(before, 0), 0.0f,
                                           lane(last, 2) - lane(before, 2), lane(last, 3)));
                    approachDir = Float4A(way.x, way.y, way.z, lane(last, 3));
                    const Vec4 &first = points.at(0);
                    const Vec4 &second = points.at(1);
                    const Float4A start =
                        normalized(Float4A(lane(second, 0) - lane(first, 0), 0.0f,
                                           lane(second, 2) - lane(first, 2), lane(second, 3)));
                    const float cosine = dotProductXYZ(towards, start);
                    connectAngle =
                        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f;
                    if (recorded) {
                        const Vec4 &end = points.at(points.size() - 1);
                        const Record003d1d90 record = {
                            Float4A(lane(end, 0), lane(end, 1), lane(end, 2), lane(end, 3)), none,
                            0};
                        generator->recorder.points.push(record);
                    }
                }
            }
            restLen += routeLength;
        }
    }
    query->restLen = restLen;
    query->approachDir = approachDir;
    query->foundCross = foundCross;
    query->crossPos = crossPos;
    query->connectAngle = connectAngle;
    if (recorded) {
        generator->recorder.foundCross = foundCross;
        generator->recorder.crossPos = crossPos;
        generator->recorder.approachDir = approachDir;
        generator->recorder.restLen = restLen;
    }
}

/* derived names: where a walker at `point` heading along `direction` (x and
 * z) reaches the line through a path point along the point's direction, in
 * the ground plane: the walker's nearest place to the path point, the
 * offset from the path point to it made unit over this file's constants
 * (divided lane by lane by its length, or by VECTOR_ONE's lane and then zero
 * where the length is under VECTOR_EPSILON's), the reach along the path
 * point's flattened unit direction that covers the offset's length; with a
 * reach ahead and `travelled` plus it within `limit`, the place reached
 * written to `hit` (the path point's y and w), and 1 returned when the place
 * is not behind the walker or is within `radius` of it; else 0. The path
 * point's flat direction and the nearest place are two functions of other
 * units, in line here by the link (tlg_game_ground003cc8f0.h). Called by
 * FUN_003ccba0 (five sites). */
int FUN_003cc8f0(const Float4 *point, const Float4 *direction, const PathPoint0051b980 *path,
                 Float4 *hit, float travelled, float limit, float radius) /* derived name */
{
    const Float4A axis = groundDirection(path->direction30);

    const Float4A &origin = path->point;
    const Float4A nearest = nearestOnGround(*point, *direction, origin);
    const float x = nearest.x - origin.x;
    const float z = nearest.z - origin.z;
    const Float4A difference(x, 0.0f, z, nearest.w);
    const Float4A unit = normalized(difference);
    const float length = sqrtf(x * x + z * z);

    int reached = 0; /* derived name */
    const float facing = axis.x * unit.x + axis.y * unit.y + axis.z * unit.z;
    if (facing > 0.0f) {
        const float reach = length / facing;
        if (travelled + reach <= limit) {
            const Float4A ahead(axis.x * reach, axis.y * reach, axis.z * reach, axis.w);
            const Float4 place(origin.x + ahead.x, origin.y + ahead.y, origin.z + ahead.z,
                               origin.w);
            *hit = place;
            const float dx = point->x - place.x;
            const float dy = point->y - place.y;
            const float dz = point->z - place.z;
            if (direction->x * (place.x - point->x) + direction->z * (place.z - point->z) >= 0.0f ||
                sqrtf(dx * dx + dy * dy + dz * dz) <= radius)
                reached = 1;
        }
    }
    return reached;
}
