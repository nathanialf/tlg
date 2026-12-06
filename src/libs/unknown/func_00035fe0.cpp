/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

void hknpWorld::FUN_00035fe0(const hknpAabbQuery &query, hkArray<int> &bodyIdsOut) const
{
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBegin("TtWorldQueryAabb");
    BroadPhaseAabbQuery broadPhaseQuery;
    intSpaceUtil.convertAabb(query.aabb, broadPhaseQuery.aabb);
    broadPhaseQuery.filter = query.filter;
    broadPhaseQuery.filterData = query.filterData;
    broadPhaseQuery.bodies = bodyManager.bodies.data;
    object1e0->queryAabb(broadPhaseQuery, bodyIdsOut);
    stream.timerEnd("Et");
}
