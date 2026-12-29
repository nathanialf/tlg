/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_distancexz.h"
#include "tlg_game_object0134b370.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b2388.h"
#include "tlg_game_query003c8210.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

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
// NONMATCHING: 14/1422 instructions in place, 6919 of 7126 bytes; the first unequal instruction of the base is at 0x3c821d.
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
    const float outer = middle < destinationDistance ? middle : destinationDistance;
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
        float walked = 0.0f;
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
            if (point && recorded) {
                const Record003d1d90 record = {point->point, point->direction30, 0};
                generator->recorder.points.push(record);
            }
            if (outer > 0.0f) {
                while (point) {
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
                    const Float4A &from = (turned ? next : point)->point;
                    const Float4A &to = (turned ? point : next)->point;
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
                        const float awayX = place.x - position.x;
                        const float awayZ = place.z - position.z;
                        const float awaySquared = awayX * awayX + awayZ * awayZ;
                        const float awayScale =
                            awaySquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(awaySquared) : 0.0f;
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
                        const float cosine = -(approach->destinationDir.x * (awayScale * awayX)) -
                                             approach->destinationDir.z * (awayScale * awayZ);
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
                            Float4A direction(-way.x, -way.y, -way.z, from.w);
                            Object0134b370 route(place, approach->pos, 0);
                            route.unknown50 = Float4A(0.1f, 10.0f, 0.1f, 1.0f);
                            route.unknown60 = Float4A(0.1f, 10.0f, 0.1f, 1.0f);
                            FUN_00912740(condor->navmesh.get(), &route);
                            if (centreDistance - limit < 2.0f && centreDistance >= limit) {
                                const float nearest = approach->minRadius;
                                const float centreScale = centreSquared - 1e-5f * 1e-5f > 0.0f
                                                              ? 1.0f / centreDistance
                                                              : 0.0f;
                                const float startX = place.x;
                                const float startZ = place.z;
                                PathPoint0051b980 *at = point;
                                while (at) {
                                    at = static_cast<PathPoint0051b980 *>(
                                        query->unknown8 ? at->next0 : at->previous8);
                                    if (!at)
                                        break;
                                    const float distance = distanceXZ(position, at->point);
                                    if (distance > nearest && distance < approach->maxRadius) {
                                        place = at->point;
                                        direction = at->direction30;
                                        taken = 1;
                                        break;
                                    }
                                    if (distance <= approach->radius) {
                                        const float less = approach->radius - distance;
                                        place = Float4A(at->point.x - at->direction30.x * less,
                                                        at->point.y - at->direction30.y * less,
                                                        at->point.z - at->direction30.z * less,
                                                        at->point.w);
                                        direction = at->direction30;
                                        taken = 1;
                                        break;
                                    }
                                    if (centreScale * centreX * (at->point.x - startX) +
                                            centreScale * centreZ * (at->point.z - startZ) >
                                        centreDistance - nearest)
                                        break;
                                }
                            }
                            if (taken) {
                                foundCross = 1;
                                crossPos = place;
                                approachDir = direction;
                                restLen = walked + reached;
                            }
                            break;
                        }
                    }
                    walked += step;
                    point = next;
                }
            }
        }
        if (!foundCross) {
            Float4A end;
            Float4A towards;
            float offset;
            if (query->unknown8) {
                const float distance = path->FrontLen;
                PathPoint0051b980 *at = path->pointAtLength(distance, offset);
                end = FUN_0051e210(path, at, offset, distance >= 0.0f).point;
            } else {
                const float distance = -path->BackLen;
                PathPoint0051b980 *at = path->pointAtLength(distance, offset);
                end = FUN_0051e210(path, at, offset, distance >= 0.0f).point;
            }
            if (query->unknown8) {
                const float distance = path->FrontLen;
                PathPoint0051b980 *at = path->pointAtLength(distance, offset);
                towards = FUN_0051e210(path, at, offset, distance >= 0.0f).direction30;
            } else {
                const float distance = -path->BackLen;
                PathPoint0051b980 *at = path->pointAtLength(distance, offset);
                towards = FUN_0051e210(path, at, offset, distance >= 0.0f).direction30;
            }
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
                approachDir =
                    normalized(Float4A(second.x - first.x, 0.0f, second.z - first.z, second.w));
                routeLength = distanceXZ(second, first);
                const float cosine = towards.x * approachDir.x + towards.y * approachDir.y +
                                     towards.z * approachDir.z;
                connectAngle =
                    acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f;
                if (recorded) {
                    const Record003d1d90 record = {first, none, 0};
                    generator->recorder.points.push(record);
                    const Record003d1d90 last = {second, none, 0};
                    generator->recorder.points.push(last);
                }
            } else {
                const Array01343a80<Vec4> &points = route.points();
                const int count = points.size();
                for (int i = 0; i < count - 1; ++i) {
                    const float x = lane(points.at(i + 1), 0) - lane(points.at(i), 0);
                    const float z = lane(points.at(i + 1), 2) - lane(points.at(i), 2);
                    routeLength += sqrtf(x * x + z * z);
                    if (recorded) {
                        const Vec4 &at = points.at(i);
                        const Record003d1d90 record = {
                            Float4A(lane(at, 0), lane(at, 1), lane(at, 2), lane(at, 3)), none, 0};
                        generator->recorder.points.push(record);
                    }
                }
                if (points.size() > 1) {
                    const Vec4 &last = points.at(points.size() - 1);
                    const Vec4 &before = points.at(points.size() - 2);
                    approachDir =
                        normalized(Float4A(lane(last, 0) - lane(before, 0), 0.0f,
                                           lane(last, 2) - lane(before, 2), lane(last, 3)));
                    const Vec4 &first = points.at(0);
                    const Vec4 &second = points.at(1);
                    const Float4A start =
                        normalized(Float4A(lane(second, 0) - lane(first, 0), 0.0f,
                                           lane(second, 2) - lane(first, 2), lane(second, 3)));
                    const float cosine =
                        towards.x * start.x + towards.y * start.y + towards.z * start.z;
                    connectAngle =
                        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f;
                    if (recorded) {
                        const Record003d1d90 record = {
                            Float4A(lane(last, 0), lane(last, 1), lane(last, 2), lane(last, 3)),
                            none, 0};
                        generator->recorder.points.push(record);
                    }
                }
            }
            restLen = routeLength + walked;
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
