/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
/* The broad phase trees and layers, one unit in the base's address order (0x13bc20 to
 * 0x142bb0): 0x13e090's unswitched gather loop spends the compile's unswitch budget before
 * the layers' removals (docs/DECISIONS.md D42). */
#include "tlg_hk_algorithm.h"
#include "tlg_lib_unknown.h"

/* The sort's order: by the minimum x (derived name). */
static inline bool lessMinX(const hkAabb16 &a, const hkAabb16 &b)
{
    return a.min[0] < b.min[0];
}

/* Boxes sorted by their minimum x, by insertion (the bucket's boxes and
 * their count handed over once, 0x13e3f0 reads the count before the walk),
 * the order a function of the two boxes (the entry's copy reaches it by
 * reference, so it is split only after the inliner, cookbook 191). */
static inline void sortEntries(hkAabb16 *entries, int numEntries)
{
    for (int i = 0; i < numEntries; i++) {
        int j = i;
        const hkAabb16 entry = entries[i];
        while (j > 0 && lessMinX(entry, entries[j - 1])) {
            entries[j] = entries[j - 1];
            j--;
        }
        entries[j] = entry;
    }
}

/* A box's centre in 32-bit words, each half taken before the sum (0x13c064 to 0x13c095, 0x13c182 to
 * 0x13c1b7), as FUN_0013cf50 makes an entry's. derived name. */
static inline void getCentre(const hkAabb16 &aabb, u32 (&centre)[3]) /* derived name */
{
    for (int i = 0; i < 3; i++) {
        centre[i] = (aabb.max[i] >> 1) + (aabb.min[i] >> 1);
    }
}

/* A box grown by such a centre, cut to 16 bits where it is compared (0x13c091, 0x13c0ac). derived
 * name. */
static inline void includeCentre(hkAabb16 &aabb, const u32 (&centre)[3]) /* derived name */
{
    for (int i = 0; i < 3; i++) {
        const u16 value = u16(centre[i]);
        aabb.max[i] = aabb.max[i] <= value ? value : aabb.max[i];
    }
    for (int i = 0; i < 3; i++) {
        const u16 value = u16(centre[i]);
        aabb.min[i] = aabb.min[i] >= value ? value : aabb.min[i];
    }
}

/* Bodies put in a leaf. Where its bucket has room for them, each body's box is put behind the last
 * one, keyed by the body's index, the boxes sorted and the node's box grown by it. Where it has not,
 * the keys of the bucket's boxes and of the bodies are gathered with the box around their centres,
 * the bucket is given back, and the node is built anew over them all. That it stands in this file is
 * inferred: the centres' box stays in registers over both loops (0x13c060, 0x13c170) although its
 * address goes to FUN_0013c340. */
void FUN_0013bc20(const u32 *bodyIndices, int numBodies, hknpBody *bodies,
                  BroadPhaseTree00142a40 *tree, int nodeIndex)
{
    BroadPhaseTree00142a40::Node &node = tree->nodes.elements[nodeIndex];
    BroadPhaseTree00142a40::Bucket &bucket = tree->buckets[node.children[0]];
    if (bucket.numEntries < tree->maxLeafEntries - numBodies) {
        for (int i = 0; i < numBodies; i++) {
            // signed here (0x13bcf0), unsigned in the gathering below (0x13c174)
            const int key = bodyIndices[i];
            hknpBody &body = bodies[key];
            hkAabb16 entry = body.aabb;
            entry.key = u16(key);
            entry.key1 = u16(key >> 16);
            body.broadPhaseId = (body.broadPhaseId & 0xe0000000) | nodeIndex;
            bucket.entries[bucket.numEntries++] = entry;
            sortEntries(bucket.entries, bucket.numEntries);
            for (int j = 0; j < 2; j++) {
                hkAabb16 &end = bucket.entries[bucket.numEntries + j];
                end.min[0] = 0xffff;
                end.min[1] = end.min[2] = 0x7fff;
                end.max[0] = end.max[1] = end.max[2] = 0;
            }
            node.aabb.includeAabb(entry);
        }
    } else {
        const int numKeys = bucket.numEntries + numBodies;
        LocalArray<int> keys(numKeys);
        hkAabb16 centres;
        centres.setEmpty();
        for (int i = 0; i < bucket.numEntries; i++) {
            const hkAabb16 &entry = bucket.entries[i];
            u32 centre[3];
            getCentre(entry, centre);
            includeCentre(centres, centre);
            keys.pushBackUnchecked(entry.getKey());
        }
        for (int i = 0; i < numBodies; i++) {
            const u32 key = bodyIndices[i];
            u32 centre[3];
            getCentre(bodies[key].aabb, centre);
            includeCentre(centres, centre);
            keys.pushBackUnchecked(key);
        }
        // the index by value: it is read ahead of the list's growth (0x13c257, 0x13c271)
        tree->freeBuckets.pushBack(node.getChild(0));
        tree->numLeaves--;
        tree->nodes.FUN_00198a70(2 * (numKeys / (tree->maxLeafEntries >> 2)) + 1);
        FUN_0013c340(tree, nodeIndex, &centres, bodies, keys.data, numKeys);
    }
}

/* A subtree waiting to be built (derived names), 32 bytes: the box around
 * its bodies' centres, its run of the keys and the node it becomes. */
struct BuildJob0013c340 /* derived name */
{
    hkAabb16 centres;
    int start;
    int count;
    int nodeIndex;
};

/* Twice a box's centre: the sum of its bounds on each axis. derived name. */
static inline void getCentreSum(const hkAabb16 &aabb, u32 (&sum)[3]) /* derived name */
{
    for (int i = 0; i < 3; i++) {
        sum[i] = aabb.max[i] + aabb.min[i];
    }
}

/* The box of such sums, in 32-bit words, made empty (0x13c57b to 0x13c5df:
 * the minima all ones, the maxima zero). derived name. */
static inline void setEmpty(hkAabbUint32 &sums) /* derived name */
{
    for (int i = 0; i < 3; i++) {
        sums.min[i] = 0xffffffff;
        sums.max[i] = 0;
    }
}

/* It grown by one body's (0x13c676 to 0x13c6b4). derived name. */
static inline void includeCentreSum(hkAabbUint32 &sums, const u32 (&sum)[3]) /* derived name */
{
    for (int i = 0; i < 3; i++) {
        sums.max[i] = hkMath::max2(sums.max[i], sum[i]);
    }
    for (int i = 0; i < 3; i++) {
        sums.min[i] = hkMath::min2(sums.min[i], sum[i]);
    }
}

/* It halved into a box of centres, the maxima first (0x13ca58 to 0x13ca87),
 * whose keys no job reads. derived name. */
static inline void halveSums(const hkAabbUint32 &sums, hkAabb16 &centres) /* derived name */
{
    for (int i = 0; i < 3; i++) {
        centres.max[i] = u16(sums.max[i] >> 1);
    }
    for (int i = 0; i < 3; i++) {
        centres.min[i] = u16(sums.min[i] >> 1);
    }
}

/* A job's run of the keys split at the centre of the longest axis of its
 * centres' box (in half when that axis is shorter than 2), the two halves'
 * centres' boxes grown as they are sorted; the first half's count made
 * back. As the build over boxes splits its indices (0x196720), a function of
 * its own: its three arrays of three words (-0x3c, -0x48, -0x54) stand ahead
 * of the caller's job arrays in the frame. The run comes by value: its start is
 * read once ahead of the extents (0x13c4cd), its count never again. derived
 * name. */
static inline int splitJob(const hkAabb16 &centres, int start, int count, const hknpBody *bodies,
                           int *keys, hkAabb16 &centresA, hkAabb16 &centresB) /* derived name */
{
    u32 extent[3];
    for (int i = 0; i < 3; i++) {
        extent[i] = centres.max[i] - centres.min[i];
    }
    int axis = extent[0] < extent[1] ? 1 : 0;
    if (extent[axis] < extent[2]) {
        axis = 2;
    }
    const u32 split = centres.max[axis] + centres.min[axis];
    // named: the base loads it alone (0x13c544), which -g leaves unfolded only for a named value
    const u32 longest = extent[axis]; /* derived name */
    int mid;
    if (longest >= 2) {
        hkAabbUint32 sumsA;
        hkAabbUint32 sumsB;
        setEmpty(sumsA);
        setEmpty(sumsB);
        int i = start;
        int j = start + count - 1;
        do {
            u32 sumI[3];
            while (i < j) {
                getCentreSum(bodies[keys[i]].aabb, sumI);
                if (sumI[axis] > split) {
                    break;
                }
                // the step is ahead of the grow in both scans: with it behind, no order of the six
                // operations comes out as the base has them (0x13c676 to 0x13c6b4)
                i++;
                includeCentreSum(sumsA, sumI);
            }
            u32 sumJ[3];
            while (j > i) {
                getCentreSum(bodies[keys[j]].aabb, sumJ);
                if (sumJ[axis] <= split) {
                    break;
                }
                j--;
                includeCentreSum(sumsB, sumJ);
            }
            if (i >= j) {
                break;
            }
            const int key = keys[i];
            keys[i] = keys[j];
            keys[j] = key;
            includeCentreSum(sumsA, sumJ);
            includeCentreSum(sumsB, sumI);
            i++;
            j--;
        } while (i <= j);
        halveSums(sumsA, centresA);
        halveSums(sumsB, centresB);
        mid = i;
    } else {
        centresA = centres;
        centresB = centres;
        mid = start + (count >> 1);
    }
    return mid - start;
}

/* A node's subtree built over the bodies the keys name, from a stack of
 * jobs, as the build over boxes does it (0x196720): a job of fewer bodies
 * than a leaf holds kept for the end, else its keys split and two nodes taken
 * for the halves; then each kept job made one leaf (0x13de80). derived
 * name. */
void FUN_0013c340(BroadPhaseTree00142a40 *tree, int nodeIndex, const hkAabb16 *centres,
                  const hknpBody *bodies, int *keys, int numKeys)
{
    hkInplaceArrayAligned16<BuildJob0013c340, 64, hkContainerTempAllocator> leafJobs;
    { // the jobs' storage is given back before the leaves are made (0x13ce9d)
        hkInplaceArrayAligned16<BuildJob0013c340, 64, hkContainerTempAllocator> jobs;
        BuildJob0013c340 &first = *jobs.expandByUnchecked(1);
        first.start = 0;
        first.count = numKeys;
        first.centres = *centres;
        first.nodeIndex = nodeIndex;
        while (jobs.getSize()) {
            const BuildJob0013c340 job = jobs[jobs.getSize() - 1];
            jobs.popBack();
            const int count = job.count;
            if (count < tree->maxLeafEntries) {
                leafJobs.pushBack(job);
                continue;
            }
            hkAabb16 centresB;
            hkAabb16 centresA;
            const int countA =
                splitJob(job.centres, job.start, count, bodies, keys, centresA, centresB);
            BuildJob0013c340 jobA;
            BuildJob0013c340 jobB;
            // each job has its node ahead of the parent's link (0x13cafb, 0x13cb2e)
            int indexA;
            tree->nodes.FUN_00196630(&indexA);
            jobA.nodeIndex = indexA;
            tree->nodes.elements[job.nodeIndex].children[0] = indexA;
            int indexB;
            tree->nodes.FUN_00196630(&indexB);
            jobB.nodeIndex = indexB;
            tree->nodes.elements[job.nodeIndex].children[1] = indexB;
            const int countB = count - countA;

            jobB.centres = centresB;
            jobB.start = job.start + countA;
            jobB.count = countB;
            if (countB < tree->maxLeafEntries) {
                leafJobs.pushBack(jobB);
            } else {
                jobs.pushBack(jobB);
            }
            jobA.centres = centresA;
            jobA.start = job.start;
            jobA.count = countA;
            if (countA < tree->maxLeafEntries) {
                leafJobs.pushBack(jobA);
            } else {
                jobs.pushBack(jobA);
            }
        }
    }

    for (int i = 0; i < leafJobs.getSize(); i++) {
        const BuildJob0013c340 &job = leafJobs[i];
        FUN_0013de80(tree, job.nodeIndex, bodies, keys + job.start, job.count);
    }
}

void BroadPhaseTree00142a40::FUN_0013cf50(u32 bodyIndex, hknpBody *bodies)
{
    Entry entry;
    entry.key = bodyIndex;
    numEntries++;
    const hkAabb16 &aabb = bodies[bodyIndex].aabb;
    for (int i = 0; i < 3; i++) {
        entry.centre.sum[i] = (aabb.max[i] >> 1) + (aabb.min[i] >> 1);
    }

    int leafIndex;
    if (root == Node::NO_CHILD) {
        Node *node = nodes.FUN_00196630(&root);
        node->aabb.setEmpty();
        numLeaves++;
        const int bucketIndex = allocateBucket();
        node->children[1] = Node::NO_CHILD;
        node->children[0] = bucketIndex;
        buckets[bucketIndex].numEntries = 0;
        leafIndex = root;
    } else {
        leafIndex = FUN_001981e0(&nodes.elements[root], this, entry.centre.sum, -1);
    }
    FUN_0013bc20(&entry.key, 1, bodies, this, leafIndex);
    nodes.FUN_00197610(&nodes.elements[root]);
}

/* An entry taken out of a leaf's bucket by its place: those behind it moved
 * down by one, the place left at the end an empty box. A function with the
 * place its parameter: the test ahead of the move has the count first
 * (0x13d326), the test at its end the counter first (0x13d344). derived name. */
static void removeEntry(BroadPhaseTree00142a40::Bucket &bucket, int index) /* derived name */
{
    bucket.numEntries--;
    for (int i = index; i < bucket.numEntries; i++) {
        bucket.entries[i] = bucket.entries[i + 1];
    }
    hkAabb16 &freed = bucket.entries[bucket.numEntries];
    freed.min[0] = 0xffff;
    freed.min[1] = freed.min[2] = 0x7fff;
    freed.max[0] = freed.max[1] = freed.max[2] = 0;
}

/* Boxes removed from one leaf by their keys (0x13d110): each entry found by
 * its key and taken out, the node's box made anew over those left when the
 * removed one touched a face of it. Defined here because the layers'
 * removal below passes it nothing in its unused third argument (dead
 * argument elimination replaces the argument with undef at the call sites
 * of a function defined in the same file). */
void FUN_0013d110(const u32 *keys, int numKeys, const hknpBody *bodies,
                  BroadPhaseTree00142a40 *tree, int nodeIndex)
{
    BroadPhaseTree00142a40::Node &node = tree->nodes.elements[nodeIndex];
    BroadPhaseTree00142a40::Bucket &bucket = tree->buckets[node.children[0]];
    /* The bucket's count is read ahead of the step of the tree's (0x13d144, 0x13d147). */
    const int numEntries = bucket.numEntries;
    tree->numEntries -= numKeys;
    if (numEntries == numKeys) {
        bucket.numEntries = 0;
        node.aabb.setEmpty();
        return;
    }
    for (int k = 0; k < numKeys; k++) {
        const u32 key = keys[k];
        int index = -1;
        for (int i = 0; i < bucket.numEntries; i++) {
            if (bucket.entries[i].getKey() == key) {
                index = i;
                break;
            }
        }
        /* Does the removed box touch a face of the node's: asked of the two boxes
         * where they lie, ahead of the count's step (the reads 0x13d2bc to 0x13d31b, the
         * step 0x13d320), the maxima and then the minima (0x13d2ec, 0x13d2ef), its answer
         * kept (0x13d391) and tested behind the freed box's words (0x13d3c1). */
        const hkAabb16 &removed = bucket.entries[index];
        const int onEdge =
            (((node.aabb.max[0] - removed.max[0] - 1) | (node.aabb.max[1] - removed.max[1] - 1) |
              (node.aabb.max[2] - removed.max[2] - 1)) |
             ((removed.min[0] - node.aabb.min[0] - 1) | (removed.min[1] - node.aabb.min[1] - 1) |
              (removed.min[2] - node.aabb.min[2] - 1))) &
            0x8000;
        removeEntry(bucket, index);
        if (onEdge) {
            hkAabb16 aabb = bucket.entries[0];
            for (int i = 1; i < bucket.numEntries; i++) {
                aabb.includeAabb(bucket.entries[i]);
            }
            node.aabb = aabb;
        }
    }
}

/* The bodies of one leaf added to it: their indices gathered from the leaf's
 * run of the keys into a buffer of the thread's stack. The run's number comes
 * ahead of its first key: the caller evaluates k first (0x13d800) and makes
 * the key's address itself (0x13d9a6 ahead of 0x13d9a8); the order of the two
 * parameters is inferred from that. derived name. */
static inline void addBodiesToLeaf(BroadPhaseTree00142a40 *tree, const u32 *bodyIndices,
                                   int numKeys, const KeyIndex0013b870 *keys, hknpBody *bodies,
                                   int nodeIndex) /* derived name */
{
    LocalBuffer<u32> indices(numKeys);
    u32 *out = indices.data;
    for (int i = 0; i < numKeys; i++) {
        *out++ = bodyIndices[keys[i].index];
    }
    FUN_0013bc20(indices.data, numKeys, bodies, tree, nodeIndex);
}

/* derived name: the bodies' boxes added to the tree, each body's broad phase id given the layer:
 * the last body on its own when the tree is empty, which gives it its first leaf; then the leaf
 * nearest each body's centre found and gathered with the body's place in the list, both in
 * buffers of the thread's stack, the leaves sorted, the bodies of each leaf added to it together
 * and the tree refitted. */
void BroadPhaseTree00142a40::FUN_0013d530(u8 layer, const u32 *bodyIndices, int numBodies,
                                          hknpBody *bodies)
{
    if (root == Node::NO_CHILD) {
        numBodies--;
        hknpBody &body = bodies[bodyIndices[numBodies]];
        body.broadPhaseId = (u32(layer) << 29) | (body.broadPhaseId & 0x1fffffff);
        FUN_0013cf50(bodyIndices[numBodies], bodies);
        if (numBodies == 0) {
            return;
        }
    }

    numEntries += numBodies;
    {
        // Both buffers are given back ahead of the refit (0x13da39 to 0x13dab7, 0x13dace).
        LocalBuffer<int> leaves(numBodies);
        LocalBuffer<KeyIndex0013b870> keys(numBodies);
        for (int i = 0; i < numBodies; i++) {
            hknpBody &body = bodies[bodyIndices[i]];
            u32 centre2[3]; /* derived name: twice the centre */
            for (int axis = 0; axis < 3; axis++) {
                centre2[axis] = (body.aabb.max[axis] >> 1) + (body.aabb.min[axis] >> 1);
            }
            body.broadPhaseId = (u32(layer) << 29) | (body.broadPhaseId & 0x1fffffff);
            leaves.data[i] = FUN_001981e0(&nodes.elements[root], this, centre2, -1);
        }
        for (int i = 0; i < numBodies; i++) {
            keys.data[i].key = leaves.data[i];
            keys.data[i].index = i;
        }

        hkAlgorithm::quickSort(keys.data, numBodies, hkAlgorithm::less<KeyIndex0013b870>());
        int nodeIndex = -1;
        int first = -1;
        for (int k = 0; k < numBodies; k++) {
            // read once and kept over the call (0x13d7e0, 0x13d912)
            const int index = keys.data[k].index; /* derived name */
            // named: the base loads it alone (0x13d7e9), as at 0x13dc30 below
            const int leaf = leaves.data[index]; /* derived name */
            if (leaf != nodeIndex) {
                if (nodeIndex != -1) {
                    addBodiesToLeaf(this, bodyIndices, k - first, keys.data + first, bodies,
                                    nodeIndex);
                }
                first = k;
                nodeIndex = leaves.data[index];
            }
        }
        addBodiesToLeaf(this, bodyIndices, numBodies - first, keys.data + first, bodies, nodeIndex);
    }
    nodes.FUN_00197610(&nodes.elements[root]);
}

/* The bodies of one leaf removed from it: their indices gathered from the
 * keys from first to last into a buffer of the thread's stack. derived
 * name. */
static inline void removeBodiesFromLeaf(BroadPhaseTree00142a40 *tree, const u32 *bodyIndices,
                                        const KeyIndex0013b870 *keys, int first, int last,
                                        const hknpBody *bodies, int nodeIndex) /* derived name */
{
    const int numInLeaf = last - first;
    LocalBuffer<u32> indices(numInLeaf);
    // stepped: the base copies the count ahead of it into the loop (0x13ddb4, 0x13ddb6)
    u32 *out = indices.data;
    for (int i = 0; i < numInLeaf; i++) {
        *out++ = bodyIndices[keys[first + i].index];
    }
    FUN_0013d110(indices.data, numInLeaf, bodies, tree, nodeIndex);
}

/* derived name: the bodies' boxes removed from the tree: each body's key (its broad phase id, the
 * leaf's node) gathered with its place in the list into a buffer of the thread's stack, the keys
 * sorted, and the bodies of each leaf removed from it together. */
void BroadPhaseTree00142a40::FUN_0013db00(const u32 *bodyIndices, int numBodies,
                                          const hknpBody *bodies)
{
    if (numBodies == 0) {
        return;
    }
    LocalBuffer<KeyIndex0013b870> keys(numBodies);
    int numKeys = 0;
    for (int i = 0; i < numBodies; i++) {
        const u32 broadPhaseId = bodies[bodyIndices[i]].broadPhaseId;
        if (broadPhaseId != 0xffffffff) {
            keys.data[numKeys].key = broadPhaseId & 0x1fffffff;
            keys.data[numKeys].index = i;
            numKeys++;
        }
    }
    if (numKeys == 0) {
        return;
    }

    hkAlgorithm::quickSort(keys.data, numKeys, hkAlgorithm::less<KeyIndex0013b870>());
    u32 nodeIndex = 0xffffffff;
    int first = -1;
    for (int k = 0; k < numKeys; k++) {
        // named: the base loads it alone (0x13dc30), which -g leaves unfolded only for a named value
        const u32 key = keys.data[k].key; /* derived name */
        if (key != nodeIndex) {
            if (nodeIndex != 0xffffffff) {
                removeBodiesFromLeaf(this, bodyIndices, keys.data, first, k, bodies, nodeIndex);
            }
            first = k;
            nodeIndex = keys.data[k].key;
        }
    }
    removeBodiesFromLeaf(this, bodyIndices, keys.data, first, numKeys, bodies, nodeIndex);
}

/* One body's box removed from a leaf (the removal of several with one
 * key). derived name. */
static inline void removeBodyFromLeaf(BroadPhaseTree00142a40 *tree, hknpBodyId bodyId,
                                      const hknpBody *bodies, int nodeIndex) /* derived name */
{
    FUN_0013d110(&bodyId.value, 1, bodies, tree, nodeIndex);
}

/* A node made one leaf over the bodies of the keys: a bucket taken for it,
 * each body's box copied in with its key and the body's broad phase id
 * pointed at the node, the node's box the union of the boxes, two empty
 * boxes past the last, then the boxes sorted by their minimum x. */
void FUN_0013de80(BroadPhaseTree00142a40 *tree, int nodeIndex, hknpBody *bodies, const u32 *keys,
                  int numKeys)
{
    BroadPhaseTree00142a40::Node &node = tree->nodes.elements[nodeIndex];
    tree->numLeaves++;
    const int bucketIndex = tree->allocateBucket();
    node.children[1] = BroadPhaseTree00142a40::Node::NO_CHILD;
    node.children[0] = bucketIndex;
    BroadPhaseTree00142a40::Bucket &bucket = tree->buckets[bucketIndex];
    bucket.numEntries = numKeys;
    for (int i = 0; i < bucket.numEntries; i++) {
        const u32 key = keys[i];
        hknpBody &body = bodies[key];
        hkAabb16 &entry = bucket.entries[i];
        entry = body.aabb;
        entry.key = u16(key);
        entry.key1 = u16(key >> 16);
        body.broadPhaseId = (body.broadPhaseId & 0xe0000000) | nodeIndex;
    }
    FUN_00185460(&node.aabb, bucket.entries, bucket.numEntries);
    for (int i = 0; i < 2; i++) {
        hkAabb16 &end = bucket.entries[bucket.numEntries + i];
        end.min[0] = 0xffff;
        end.min[1] = end.min[2] = 0x7fff;
        end.max[0] = end.max[1] = end.max[2] = 0;
    }
    hkAlgorithm::quickSort(bucket.entries, bucket.numEntries, hkAlgorithm::less<hkAabb16>());
}

/* The box grown by a point, as the rebuild's bounds are (derived name; the
 * box's own setEmpty and includeAabb are in the header). */
static inline void includeCentre(hkAabb16 &aabb, const BroadPhaseTree00142a40::Entry &entry)
{
    for (int i = 0; i < 3; i++) {
        const u16 centre = u16(entry.centre.sum[i] >> 1);
        aabb.max[i] = aabb.max[i] <= centre ? centre : aabb.max[i];
    }
    for (int i = 0; i < 3; i++) {
        const u16 centre = u16(entry.centre.sum[i] >> 1);
        aabb.min[i] = aabb.min[i] >= centre ? centre : aabb.min[i];
    }
}

/* A box's key: its body's index, split over the box's two key words. */
static inline u32 entryKey(const hkAabb16 &entry)
{
    return (u32(entry.key1) << 16) | entry.key;
}

/* A bucket's boxes onto a rebuild list, each as its key and its centres. */
static inline void appendEntries(BroadPhaseTree00142a40::Entry *list,
                                 const BroadPhaseTree00142a40::Bucket &bucket)
{
    for (int i = 0; i < bucket.numEntries; i++) {
        const hkAabb16 &entry = bucket.entries[i];
        list[i].key = entryKey(entry);
        list[i].centre.sum[0] = entry.min[0] + entry.max[0];
        list[i].centre.sum[1] = entry.min[1] + entry.max[1];
        list[i].centre.sum[2] = entry.min[2] + entry.max[2];
    }
}

// NONMATCHING: written as the function the program has, for its callers'
// sake (its first and fourth arguments are not read, so 3.3's
// DeadArgumentElimination passes neither from a caller in this unit); in
// progress (docs/NOTES.md, Rounds 56 to 58). The frame is the base's under
// D35. Classified: the leaf jobs' gather loop stands twice in the base
// (0x140250, 0x140430), split on the split test behind the loop's guard
// (0x140221, 0x140237): the unswitch at -O2 of D42, which the installed
// compiler does not make (D173). Open beside it: the two dissolve loops'
// block order; the extent, read and shifted again behind the left one
// (0x13f2ec, 0x13ed26); the dissolved boxes' stores, counted from the key in
// the base (0x13f22c); the other buffer's index, shifted once in the base
// (0x13eaef).
void FUN_0013e090(BroadPhaseLayers00142a40 *layers, BroadPhaseTree00142a40 *tree,
                  const hknpBody *bodies, int layer, bool keepAabbs, int maxAgedLeaves)
{
    typedef BroadPhaseTree00142a40::Node Node;
    typedef BroadPhaseTree00142a40::Bucket Bucket;
    typedef BroadPhaseTree00142a40::Entry Entry;

    if (tree->root == Node::NO_CHILD || tree->numEntries == 0) {
        return;
    }
    tree->nodes.FUN_00196570(tree->numLeaves * 4);

    /* The tree walked into items and leaves. */
    TreeWalk0013b790 walk(tree, tree->numLeaves, &tree->nodes.elements[tree->root]);

    /* Each bucket's leaf, and each leaf's box and whether it went. */
    u32 maxBucket = 0;
    for (int i = 0; i < walk.leaves.size; i++) {
        const u32 bucket = u32(walk.leaves[i]->children[0]);
        maxBucket = hkMath::max2(maxBucket, bucket);
    }
    const int numLeaves = tree->numLeaves;

    /* One object (0xa40 bytes): built in this order as the base builds
     * them, laid out in ascending order of address, and the walk's item
     * counter, dead before it is built, shares its first bytes. */
    struct Leaves /* derived name */ {
        TempInplaceArray<int, 128> leafOfBucket;
        TempInplaceArray<bool, 1024> removed;
        hkInplaceArrayAligned16<hkAabb16, 64> aabbs;
    } leaves;

    leaves.leafOfBucket.setSize(hkContainerTempAllocator::get(), int(maxBucket) + 1);
    leaves.aabbs.setSize(numLeaves);
    leaves.removed.setSize(hkContainerTempAllocator::get(), numLeaves);
    for (int i = 0; i < walk.leaves.size; i++) {
        leaves.leafOfBucket[walk.leaves[i]->children[0]] = i;
    }
    for (int i = 0; i < numLeaves; i++) {
        leaves.removed[i] = false;
    }

    /* The boxes refreshed from their bodies, two at a time. */
    if (!keepAabbs) {
        for (int i = 0; i < tree->numLeaves; i++) {
            Bucket &bucket = tree->buckets[walk.leaves[i]->children[0]];
            const int numEntries = bucket.numEntries;
            const int numPairs = numEntries & ~1;
            int j = 0;
            for (; j < numPairs; j += 2) {
                hkAabb16 &first = bucket.entries[j];
                hkAabb16 &second = bucket.entries[j + 1];
                const u16 firstKey = first.key;
                const u16 firstKey1 = first.key1;
                const u16 secondKey = second.key;
                const u16 secondKey1 = second.key1;
                first = bodies[entryKey(first)].aabb;
                second = bodies[entryKey(second)].aabb;
                first.key = firstKey;
                first.key1 = firstKey1;
                second.key = secondKey;
                second.key1 = secondKey1;
            }
            for (; j < numEntries; j++) {
                hkAabb16 &entry = bucket.entries[j];
                const u16 key = entry.key;
                const u16 key1 = entry.key1;
                entry = bodies[entryKey(entry)].aabb;
                entry.key = key;
                entry.key1 = key1;
            }
        }
    }

    /* Beyond the number given, every bucket ages and the youngest of that
     * many restart. */
    if (tree->numLeaves > maxAgedLeaves) {
        LocalArray<LeafAge0013b6c0> ages(walk.leaves.size);
        ages.setSize(walk.leaves.size);
        for (int i = 0; i < walk.leaves.size; i++) {
            Bucket &bucket = tree->buckets[walk.leaves[i]->children[0]];
            ages[i].age = bucket.age;
            ages[i].leaf = i;
            bucket.age++;
        }
        if (ages.size >= 2) {
            hkAlgorithm::quickSortRecursive(ages.data, 0, ages.size - 1,
                                            hkAlgorithm::less<LeafAge0013b6c0>());
        }
        for (int i = walk.leaves.size - maxAgedLeaves; i < walk.leaves.size; i++) {
            tree->buckets[walk.leaves[ages[i].leaf]->children[0]].age = 0;
        }
    }

    /* Empty buckets freed, the others' boxes of their centres; a leaf whose
     * bucket aged gets its box and its sort back. */
    for (int i = 0; i < walk.leaves.size; i++) {
        Node *leaf = walk.leaves[i];
        const int bucketIndex = leaf->children[0];
        Bucket *const buckets = tree->buckets.data;
        Bucket &bucket = buckets[u32(bucketIndex)];
        const int leafIndex = leaves.leafOfBucket[bucketIndex];
        if (bucket.numEntries == 0) {
            bool &leafRemoved = leaves.removed[leafIndex];
            tree->freeBuckets.pushBack(bucketIndex);
            tree->numLeaves--;
            leafRemoved = true;
        } else {
            hkAabb16 &leafAabb = leaves.aabbs[leafIndex];
            FUN_001854b0(&leafAabb, bucket.entries, bucket.numEntries);
            leafAabb.key = 0;
        }
        if (!keepAabbs) {
            Bucket &aged = buckets[bucketIndex];
            if (aged.age != 0) {
                FUN_00185460(&leaf->aabb, aged.entries, aged.numEntries);
                sortEntries(aged.entries, aged.numEntries);
            }
        }
    }

    /* The rebuild: a node's job splits its leaves' boxes and the boxes it
     * inherited at the middle of their bounds on the longest axis. */
    struct Job {
        int node;
        int start;
        int numInherited;
        int count;
        int buffer;
        int item;
    };

    struct LeafJob {
        int node;
        Entry *inherited;
        int numInherited;
        int count;
    };

    hkArray<LeafJob>::Temp leafJobs;
    leafJobs.reserve(hkContainerTempAllocator::get(), tree->numLeaves);
    LocalBuffer<Entry> buffers[2] = {tree->numEntries, tree->numEntries};
    TempInplaceArray<Job, 64> jobs;
    Job &first = *jobs.expandByUnchecked(1);
    first.node = tree->root;
    first.start = 0;
    first.numInherited = 0;
    first.count = tree->numEntries;
    first.buffer = 0;
    first.item = 0;
    TempInplaceArray<int, 64> droppedNodes;
    while (jobs.getSize()) {
        const Job job = jobs[jobs.getSize() - 1];
        jobs.popBack();
        const int other = job.buffer ^ 1;
        Node *node = &tree->nodes.elements[job.node];
        if (node->children[1] == Node::NO_CHILD || job.count <= tree->maxLeafEntries) {
            LeafJob &leafJob = leafJobs.expandOne(hkContainerTempAllocator::get());
            leafJob.node = job.node;
            leafJob.inherited = buffers[other].data + job.start;
            leafJob.numInherited = job.numInherited;
            leafJob.count = job.count;
            continue;
        }

        /* The bounds of each side's leaves and of the inherited centres. */
        const TreeWalk0013b790::Item &item = walk.items[job.item];
        const int numLeft = item.numLeft;
        const int numRight = item.numRight;
        const int firstLeaf = item.firstLeaf;
        hkAabb16 childAabbs[2];
        childAabbs[0].setEmpty();
        for (int i = 0; i < numLeft; i++) {
            const int leafIndex = leaves.leafOfBucket[walk.leaves[firstLeaf + i]->children[0]];
            if (!leaves.removed[leafIndex]) {
                childAabbs[0].includeAabb(leaves.aabbs[leafIndex]);
            }
        }
        childAabbs[1].setEmpty();
        int numRightEntries = 0;
        for (int i = 0; i < numRight; i++) {
            const int bucketIndex = walk.leaves[firstLeaf + numLeft + i]->children[0];
            const int leafIndex = leaves.leafOfBucket[bucketIndex];
            if (!leaves.removed[leafIndex]) {
                numRightEntries += tree->buckets[bucketIndex].numEntries;
                childAabbs[1].includeAabb(leaves.aabbs[leafIndex]);
            }
        }
        hkAabb16 aabb = childAabbs[0];
        aabb.includeAabb(childAabbs[1]);
        int numInherited = job.numInherited;
        for (int i = 0; i < numInherited; i++) {
            includeCentre(aabb, buffers[other].data[job.start + i]);
        }

        int extent[3];
        for (int i = 0; i < 3; i++) {
            extent[i] = aabb.max[i] - aabb.min[i];
        }
        int axis = u32(extent[0]) < u32(extent[1]) ? 1 : 0;
        if (u32(extent[axis]) < u32(extent[2])) {
            axis = 2;
        }
        const u32 middle = (aabb.max[axis] >> 1) + (aabb.min[axis] >> 1);
        const u32 slack = u32(extent[axis]) >> 4;

        /* The other buffer, behind the loop that reads it by index (0x13eb71):
         * its place is made once (0x13ecc1), and the two loops that dissolve
         * leaves (0x13f210, 0x13f3b1) and the partition read through it. */
        const LocalBuffer<Entry> &inherited = buffers[other]; /* derived name */

        /* A leaf that reaches well past the middle on the other side, and
         * has not aged, is dissolved into the boxes the children inherit. */
        const u32 upper = middle + slack;
        if (childAabbs[0].max[axis] > upper) {
            for (int i = 0; i < numLeft; i++) {
                const int bucketIndex = walk.leaves[firstLeaf + i]->children[0];
                Bucket &bucket = tree->buckets[bucketIndex];
                if (bucket.age != 0) {
                    continue;
                }
                const int leafIndex = leaves.leafOfBucket[bucketIndex];
                if (leaves.removed[leafIndex] || leaves.aabbs[leafIndex].max[axis] <= upper) {
                    continue;
                }
                appendEntries(inherited.data + (job.start + numInherited), bucket);
                numInherited += bucket.numEntries;
                tree->freeBuckets.pushBack(bucketIndex);
                tree->numLeaves--;
                leaves.removed[leafIndex] = true;
            }
        }
        const u32 lower = middle - slack;
        if (childAabbs[1].min[axis] < lower) {
            for (int i = 0; i < numRight; i++) {
                const int bucketIndex = walk.leaves[firstLeaf + numLeft + i]->children[0];
                Bucket &bucket = tree->buckets[bucketIndex];
                if (bucket.age != 0) {
                    continue;
                }
                const int leafIndex = leaves.leafOfBucket[bucketIndex];
                if (leaves.removed[leafIndex] || leaves.aabbs[leafIndex].min[axis] >= lower) {
                    continue;
                }
                appendEntries(inherited.data + (job.start + numInherited), bucket);
                numInherited += bucket.numEntries;
                tree->freeBuckets.pushBack(bucketIndex);
                tree->numLeaves--;
                leaves.removed[leafIndex] = true;
                numRightEntries -= bucket.numEntries;
            }
        }

        /* The inherited boxes partitioned into this job's buffer: the left
         * ones from the start, the right ones down from the end of the
         * right side's room. */
        Entry *const leftStart = buffers[job.buffer].data + job.start;
        Entry *const rightStart =
            buffers[job.buffer].data + (job.start + job.count - 1 - numRightEntries);
        Entry *left = leftStart;
        Entry *right = rightStart;
        for (int i = 0; i < numInherited; i++) {
            const Entry entry = inherited.data[job.start + i];
            if (entry.centre.sum[axis] > 2 * middle) {
                right->key = entry.key;
                right->centre = entry.centre;
                right--;
            } else {
                left->key = entry.key;
                left->centre = entry.centre;
                left++;
            }
        }
        const int split = job.start + int(right - leftStart) + 1;
        const int numLeftEntries = split - job.start;

        /* A side left with nothing gives its node up: the other child moves
         * into this node, and the empty side's subtree is dropped. */
        Node *nodes = tree->nodes.elements.data;
        const int leftChild = node->children[0];
        const int rightChild = node->children[1];
        const int leftItem = item.leftItem;
        const int rightItem = item.rightItem;
        int leftNode = leftChild;
        int rightNode = rightChild;
        if (numLeftEntries == 0) {
            *node = nodes[rightChild];
            tree->nodes.FUN_00198a20(rightChild);
            droppedNodes.pushBack(hkContainerTempAllocator::get(), leftChild);
            rightNode = job.node;
        }
        if (job.count == numLeftEntries) {
            *node = nodes[leftChild];
            tree->nodes.FUN_00198a20(leftChild);
            droppedNodes.pushBack(hkContainerTempAllocator::get(), rightChild);
            leftNode = job.node;
        }
        /* Each side's job is made whole ahead of the array's question (0x13f011,
         * 0x13f0ae) and counted last (0x13f089, 0x13f13b). */
        if (numLeftEntries != 0) {
            Job leftJob;
            leftJob.node = leftNode;
            leftJob.start = job.start;
            leftJob.numInherited = int(left - leftStart);
            leftJob.count = numLeftEntries;
            leftJob.buffer = other;
            leftJob.item = leftItem;
            jobs.pushBack(hkContainerTempAllocator::get(), leftJob);
        }
        if (job.count != numLeftEntries) {
            Job rightJob;
            rightJob.node = rightNode;
            rightJob.start = split;
            rightJob.numInherited = int(rightStart - right);
            rightJob.count = job.count - numLeftEntries;
            rightJob.buffer = other;
            rightJob.item = rightItem;
            jobs.pushBack(hkContainerTempAllocator::get(), rightJob);
        }
    }

    /* The dropped subtrees' nodes back to the pool. */
    for (int i = 0; i < droppedNodes.size; i++) {
        LocalArray<int> innerNodes(tree->numLeaves);
        LocalArray<int> leafNodes(tree->numLeaves);
        FUN_001985d0(droppedNodes[i], tree, &innerNodes, &leafNodes);
        for (int j = 0; j < leafNodes.size; j++) {
            tree->nodes.FUN_00198a20(leafNodes[j]);
        }
        for (int j = 0; j < innerNodes.size; j++) {
            tree->nodes.FUN_00198a20(innerNodes[j]);
        }
    }

    /* Each leaf job: a leaf that inherited nothing keeps its bucket (its
     * box and sort back unless its bucket aged); any other gathers the
     * keys of its subtree's buckets and the inherited ones and is rebuilt
     * over them. */
    while (leafJobs.size != 0) {
        const LeafJob leafJob = leafJobs[leafJobs.size - 1];
        leafJobs.size--;
        Node *nodes = tree->nodes.elements.data;
        Node &node = nodes[leafJob.node];
        if (leafJob.numInherited == 0 && node.children[1] == Node::NO_CHILD) {
            if (!keepAabbs) {
                Bucket &bucket = tree->buckets[node.children[0]];
                if (bucket.age == 0) {
                    FUN_00185460(&node.aabb, bucket.entries, bucket.numEntries);
                    sortEntries(bucket.entries, bucket.numEntries);
                }
            }
            continue;
        }

        const bool split = leafJob.count > tree->maxLeafEntries;
        hkAabb16 centres;
        centres.setEmpty();
        if (split) {
            for (int i = 0; i < leafJob.numInherited; i++) {
                includeCentre(centres, leafJob.inherited[i]);
            }
        }
        LocalArray<int> leafNodes(tree->numLeaves + 1);
        LocalArray<int> innerNodes(tree->numLeaves);
        if (node.children[1] == Node::NO_CHILD) {
            leafNodes.pushBackUnchecked(leafJob.node);
        }
        hkArray<int>::Temp keys(leafJob.numInherited);
        keys.reserve(hkContainerTempAllocator::get(), leafJob.count);
        for (int i = 0; i < leafJob.numInherited; i++) {
            keys[i] = leafJob.inherited[i].key;
        }
        int numKeys = leafJob.numInherited;
        for (int child = 0; child < 2; child++) {
            if (node.children[1] != Node::NO_CHILD) {
                FUN_001985d0(node.children[child], tree, &innerNodes, &leafNodes);
            }
            for (int i = 0; i < leafNodes.size; i++) {
                const int bucketIndex = tree->nodes.elements[leafNodes[i]].children[0];
                const int leafIndex = leaves.leafOfBucket[bucketIndex];
                if (!leaves.removed[leafIndex]) {
                    if (split) {
                        centres.includeAabb(leaves.aabbs[leafIndex]);
                    }
                    const Bucket &bucket = tree->buckets[bucketIndex];
                    for (int j = 0; j < bucket.numEntries; j++) {
                        keys.pushBackUnchecked(int(entryKey(bucket.entries[j])));
                    }
                    numKeys += bucket.numEntries;
                    tree->freeBuckets.pushBack(bucketIndex);
                    tree->numLeaves--;
                }
                if (leafNodes[i] != leafJob.node) {
                    tree->nodes.FUN_00198a20(leafNodes[i]);
                }
            }
            for (int i = 0; i < innerNodes.size; i++) {
                tree->nodes.FUN_00198a20(innerNodes[i]);
            }
            leafNodes.size = 0;
            innerNodes.size = 0;
        }
        if (split) {
            FUN_0013c340(tree, leafJob.node, &centres, bodies, keys.data, numKeys);
        } else {
            FUN_0013de80(tree, leafJob.node, bodies, keys.data, numKeys);
        }
    }

    tree->nodes.FUN_00197610(&tree->nodes.elements[tree->root]);
}

/* The broad phase's trees by layer (0x140a60): the marked bodies' field for
 * every body, the configuration held, a tree for each of its layers, and each
 * pair of layers either of which collides with the other. */
BroadPhaseLayers00142a40::BroadPhaseLayers00142a40(int bodyCapacity, hknpBroadPhaseConfig *config_)
    : markedBodies(bodyCapacity, 0), lowestMarkedId(0xffffffff), highestMarkedId(0), tasks(HK_NULL)
{
    config = config_;
    numLayers = config_->getNumLayers();
    for (u8 i = 0; i < numLayers; i++) {
        const hknpBroadPhaseConfig::Layer *layer = config_->FUN_00154e00(i);
        trees[i] = new BroadPhaseTree00142a40(0x1d);
        flag50[i] = layer->isVolatile;
        updatePending[i] = false;
    }
    for (u8 i = u8(numLayers); i < 8; i++) {
        trees[i] = HK_NULL;
    }
    for (u8 i = 0; i < numLayers; i++) {
        const hknpBroadPhaseConfig::Layer *layerA = config_->FUN_00154e00(i);
        for (u8 j = i; j < numLayers; j++) {
            const hknpBroadPhaseConfig::Layer *layerB = config_->FUN_00154e00(j);
            if ((layerA->collideWithLayerMask & (1 << j)) ||
                (layerB->collideWithLayerMask & (1 << i))) {
                layerPairs.pushBack(i);
                layerPairs.pushBack(j);
            }
        }
    }
}

/* The broad phase's trees by layer destroyed (the compiler's D0 at 0x140e20
 * and D1 at 0x140e70): each layer's tree and the tasks deleted, then the
 * marked bodies, the layer pairs and the configuration's reference. */
BroadPhaseLayers00142a40::~BroadPhaseLayers00142a40()
{
    for (int i = 0; i < numLayers; i++) {
        delete trees[i];
    }
    delete tasks;
}

/* derived name: one body is taken straight from its leaf; several are
 * gathered layer by layer (the layers counted in a byte) into a buffer of
 * the thread's stack and removed from each layer's tree that holds some of
 * them; each removed body's mark cleared. */
// The array's destructor: the conditional size clear is the base's (0x141240 to 0x14124a), then the local
// block's free, then hkArray's.
void BroadPhaseLayers00142a40::FUN_00140ff0(const hknpBodyId *bodyIds, int numBodies,
                                            hknpBody *bodies)
{
    LocalArray<u8> bodyLayers(numBodies);
    bodyLayers.setSize(numBodies);
    config->FUN_00154e10(bodyIds, numBodies, bodies, bodyLayers.data);

    if (numBodies == 1) {
        const u8 layer = bodyLayers.data[0];
        hknpBody &body = bodies[bodyIds[0].value];
        body.broadPhaseId = (u32(layer) << 29) | (body.broadPhaseId & 0x1fffffff);
        trees[layer]->FUN_0013cf50(bodyIds[0].value, bodies);
        updatePending[layer] = true;
        return;
    }

    LocalArray<u32> indices(numBodies);
    for (u8 layer = 0; layer < numLayers; layer++) {
        int numInLayer = 0;
        for (int i = 0; i < numBodies; i++) {
            if (bodyLayers.data[i] == layer) {
                indices.data[numInLayer++] = bodyIds[i].value;
            }
        }
        if (numInLayer) {
            trees[layer]->FUN_0013d530(layer, indices.data, numInLayer, bodies);
            updatePending[layer] = true;
        }
    }
}

void BroadPhaseLayers00142a40::FUN_001412e0(const hknpBodyId *bodyIds, int numBodies,
                                            const hknpBody *bodies)
{
    if (numBodies == 1) {
        const u32 broadPhaseId = bodies[bodyIds[0].value].broadPhaseId;
        if (broadPhaseId != u32(-1)) {
            const int layer = broadPhaseId >> 29;
            removeBodyFromLeaf(trees[layer], bodyIds[0], bodies, broadPhaseId & 0x1fffffff);
            updatePending[layer] = true;
            const u32 index = bodyIds[0].value;
            if (index < u32(markedBodies.storage.numBits)) {
                markedBodies.clear(index);
            }
        }
        return;
    }

    LocalArray<u32> indices(numBodies);
    for (u8 layer = 0; layer < numLayers; layer++) {
        int numInLayer = 0;
        for (int i = 0; i < numBodies; i++) {
            const u32 index = bodyIds[i].value;
            const u32 broadPhaseId = bodies[index].broadPhaseId;
            if ((broadPhaseId & 0x1fffffff) != 0x1fffffff && (broadPhaseId >> 29) == layer) {
                indices.data[numInLayer++] = index;
                if (bodyIds[i].value < u32(markedBodies.storage.numBits)) {
                    markedBodies.clear(bodyIds[i].value);
                }
            }
        }
        if (numInLayer) {
            trees[layer]->FUN_0013db00(indices.data, numInLayer, bodies);
            updatePending[layer] = true;
        }
    }
}

/* Every bit set between two bits of a field, both counted in, handed to a function object from the
 * lowest up; the range is held to the field first. A word is read again behind each bit
 * (0x14200c). derived names. */
template <typename Function>
static inline void forEachBitSet(const hkBitField &bits, int firstBit, int lastBit,
                                 Function &function) /* derived name */
{
    firstBit = hkMath::max2(firstBit, 0);
    lastBit = hkMath::min2(lastBit, bits.storage.numBits - 1);
    if (lastBit >= firstBit) {
        const int firstWord = firstBit >> 5;
        const int numWords = (lastBit >> 5) - firstWord + 1;
        // stepped: the count beside it stays 32 bits wide (0x141604, 0x142016 to 0x142022)
        const u32 *word = bits.storage.words.data + firstWord;
        for (int i = 0; i < numWords; i++, word++) {
            u32 mask = 0xffffffff;
            while (const u32 bitsLeft = *word & mask) {
                const int bit = countTrailingZeros(bitsLeft);
                mask &= 0xfffffffe << bit; // ahead of the call (0x141697)
                function((firstWord + i) * 32 + bit);
            }
        }
    }
}

/* Bodies moved to the trees of their layers, which the configuration is asked for: a body whose
 * layer changed, or whose layer's tree is not volatile, gathered for the tree it leaves and for the
 * one it enters, and both groups handed to the trees whenever one is full, and at the end. The
 * order of the arguments is that of FUN_00140ff0 and FUN_001412e0: they are read ahead of the timer,
 * the ids behind the two pointers beside each other (0x141702 to 0x141710, 0x14205d to 0x142079),
 * and held over every call. derived name. */
static void updateBodies(BroadPhaseLayers00142a40 *layers, const hknpBodyId *bodyIds, int numBodies,
                         hknpBody *bodies, u8 *bodyLayers) /* derived name */
{
    D_16dc078->timerBegin("TtGetLayerIndices");
    layers->config->FUN_00154e10(bodyIds, numBodies, bodies, bodyLayers);
    D_16dc078->timerEnd("Et");

    hkInplaceArray<u32, 64> removed[8]; /* derived name */
    hkInplaceArray<u32, 64> added[8];   /* derived name */
    for (int i = 0; i < numBodies; i++) {
        const u32 oldLayer = bodies[bodyIds[i].value].broadPhaseId >> 29;
        const u32 newLayer = bodyLayers[i];
        if (oldLayer != newLayer || !layers->flag50[newLayer]) {
            removed[oldLayer].pushBackUnchecked(bodyIds[i].value);
            added[newLayer].pushBackUnchecked(bodyIds[i].value);
            if (removed[oldLayer].size == 64 || added[newLayer].size == 64) {
                for (u8 layer = 0; layer < layers->numLayers; layer++) {
                    if (removed[layer].size > 0) {
                        layers->trees[layer]->FUN_0013db00(removed[layer].data, removed[layer].size,
                                                           bodies);
                        layers->updatePending[layer] = true;
                        removed[layer].setSizeUnchecked(0);
                    }
                }
                for (u8 layer = 0; layer < layers->numLayers; layer++) {
                    if (added[layer].size > 0) {
                        layers->trees[layer]->FUN_0013d530(layer, added[layer].data,
                                                           added[layer].size, bodies);
                        layers->updatePending[layer] = true;
                        added[layer].setSizeUnchecked(0);
                    }
                }
            }
        }
    }

    // What is left; the arrays die here and are not emptied (0x141b9a to 0x141bf4).
    for (u8 layer = 0; layer < layers->numLayers; layer++) {
        if (removed[layer].size > 0) {
            layers->trees[layer]->FUN_0013db00(removed[layer].data, removed[layer].size, bodies);
            layers->updatePending[layer] = true;
        }
    }
    for (u8 layer = 0; layer < layers->numLayers; layer++) {
        if (added[layer].size > 0) {
            layers->trees[layer]->FUN_0013d530(layer, added[layer].data, added[layer].size, bodies);
            layers->updatePending[layer] = true;
        }
    }
}

namespace
{
/* What the walk over the marked bodies calls (0x14155c to 0x141582): the bodies that are in the
 * broad phase collected and updated 256 at a time. derived names. */
struct MarkedBodyUpdater /* derived name */
{
    MarkedBodyUpdater(BroadPhaseLayers00142a40 *layers_, hknpBody *bodies_)
        : layers(layers_), bodies(bodies_)
    {
    }

    /* What is left is given to the trees when the walk is over. The count is tested here and not in
     * flush(): a full buffer's is not (0x1419b1), and the ids' address stands at this test
     * (0x142036) for their own destructor (0x14298f, 0x142998). */
    ~MarkedBodyUpdater()
    {
        if (bodyIds.size) {
            flush();
        }
    }

    void operator()(int bodyIndex)
    {
        if (bodies[bodyIndex].broadPhaseId != 0xffffffff) {
            bodyIds.pushBackUnchecked(hknpBodyId(bodyIndex));
            if (bodyIds.size == 256) {
                flush();
            }
        }
    }

    /* The collected bodies moved to the trees of their layers, which the configuration is asked for.
     * In line at both of its sites in the base (0x1416eb to 0x141ff6 and 0x142046 to 0x142968, the
     * same statements in the same order). Unmarked it is refused at both: the inliner stops at 230
     * over its limit of 225, and with the plain keyword at 330 over 325; updateBodies(), which it
     * holds, is priced at 2,505. */
    FORCEINLINE void flush()
    {
        u8 bodyLayers[256];
        updateBodies(layers, bodyIds.data, bodyIds.size, bodies, bodyLayers);
        bodyIds.setSizeUnchecked(0);
    }

    BroadPhaseLayers00142a40 *layers;
    hknpBody *bodies;
    hkInplaceArray<hknpBodyId, 256> bodyIds;
};
} // namespace

/* The marked bodies updated; the collected ids are given back here, ahead of the marks' clear
 * (0x142971 to 0x142998, 0x14299f). derived name. */
static inline void updateMarkedBodies(BroadPhaseLayers00142a40 *layers,
                                      hknpBody *bodies) /* derived name */
{
    MarkedBodyUpdater updater(layers, bodies);
    forEachBitSet(layers->markedBodies, layers->lowestMarkedId, layers->highestMarkedId, updater);
}

/* The bodies marked since the last update taken out of the trees they are in and put into those of
 * their layers, then every mark cleared and the range of the marks emptied. */
// NONMATCHING: the base's 5,427 bytes, 967 of 980 instructions equal. Left: the address of the bytes
// for the layers, made ahead of the timer's branch at the second emptying (0x142072) and here in the
// call's block behind it. As a member of the updater the bytes have one address for both emptyings:
// EarlyCSE joins the two once updateMarkedBodies() is in line here, and the base's are apart.
void FUN_00141500(BroadPhaseLayers00142a40 *layers, hknpBody *bodies)
{
    D_16dc078->timerBegin("TtUpdateDirtyBodies");
    updateMarkedBodies(layers, bodies);
    hkArray<u32> &words = layers->markedBodies.storage.words;
    hkString::memSet4(words.data, 0, words.size);
    layers->lowestMarkedId = 0xffffffff;
    layers->highestMarkedId = 0;
    D_16dc078->timerEnd("Et");
}

/* A layer's volatile tree updated, its boxes refreshed from the bodies and
 * no bucket's age reset beyond the tree's own leaves, then the layer's
 * pending flag cleared. */
void FUN_00142a40(BroadPhaseLayers00142a40 *layers, const hknpBody *bodies, int layer)
{
    D_16dc078->timerBegin("TtUpdateVolatileTree");
    BroadPhaseTree00142a40 *tree = layers->trees[layer];
    FUN_0013e090(layers, tree, bodies, layer, false, tree->numLeaves);
    layers->updatePending[layer] = false;
    D_16dc078->timerEnd("Et");
}

/* A layer's non-volatile tree updated, its boxes refreshed from the bodies
 * only when asked (0x142af0, from the layer task at 0x18d1da). */
void FUN_00142af0(BroadPhaseLayers00142a40 *layers, const hknpBody *bodies, int layer,
                  bool refreshAabbs)
{
    D_16dc078->timerBegin("TtUpdateNonVolatileTree");
    BroadPhaseTree00142a40 *tree = layers->trees[layer];
    FUN_0013e090(layers, tree, bodies, layer, !refreshAabbs, tree->numLeaves);
    layers->updatePending[layer] = false;
    D_16dc078->timerEnd("Et");
}

/* The two layer updates' timer ends keep their own counter reads (the
 * tail merge stops at the asm, docs/DECISIONS.md D34). */
void FUN_00142bb0(BroadPhaseLayers00142a40 *layers, hknpBody *bodies, int mode)
{
    D_16dc078->timerBegin("TtUpdateBroadPhase");
    if (layers->lowestMarkedId <= layers->highestMarkedId) {
        FUN_00141500(layers, bodies);
    }
    for (int i = 0; i < layers->numLayers; i++) {
        if (layers->trees[i]->numEntries > 0) {
            if (layers->flag50[i]) {
                FUN_00142a40(layers, bodies, i);
            } else if (layers->updatePending[i] || mode == 1) {
                FUN_00142af0(layers, bodies, i, mode == 1);
            }
        }
        layers->updatePending[i] = false;
    }
    D_16dc078->timerEnd("Et");
}

/* The buckets of the leaves under a node whose boxes meet a box, walked down the boxes that meet it. A
 * function of its own, in line at both of its sites in the base (0x1435fc to 0x14379b and 0x143a40 to
 * 0x143bdb, the same statements in the same order), its stack at rbp - 0x240 above the caller's list
 * at rbp - 0x450. Unmarked it is refused at both: it is priced at 530 a site, over the inliner's limit
 * of 225 and over the 325 of the plain keyword. derived name. */
static FORCEINLINE void collectBuckets(int nodeIndex, const BroadPhaseTree00142a40 *tree,
                                       const hkAabb16 &aabb,
                                       hkArray<int> &bucketIndicesOut) /* derived name */
{
    hkInplaceArray<int, 128> stack;
    while (true) {
        const BroadPhaseTree00142a40::Node &node = tree->nodes.elements[nodeIndex];
        if (!node.aabb.disjoint(aabb)) {
            // read once, ahead of the stack's growth (0x14369b, 0x14373c, 0x14365b)
            nodeIndex = node.getChild(1);
            if (nodeIndex != BroadPhaseTree00142a40::Node::NO_CHILD) {
                stack.pushBack(node.getChild(0));
                continue;
            }
            bucketIndicesOut.pushBack(node.children[0]);
        }
        if (stack.getSize() == 0) {
            break;
        }
        nodeIndex = stack[stack.getSize() - 1];
        stack.popBack();
    }
}

/* Each layer the query's filter lets through (0x1435b8): the buckets of its tree's leaves whose boxes
 * meet the query's gathered, then the bodies of those buckets' boxes that meet it too and that the
 * filter lets through (0x14385d) added to the ids. */
void BroadPhaseLayers00142a40::FUN_00143550(const BroadPhaseAabbQuery &query,
                                            hkArray<int> &bodyIdsOut) const
{
    for (u8 layer = 0; layer < numLayers; layer++) {
        if (!query.filter || query.filter->FUN_00167ad0(5, layer)) {
            const BroadPhaseTree00142a40 *tree = trees[layer];
            // read here and again in the test below, the list's stores between (0x1435d6, 0x1435fc)
            const int root = tree->root;
            hkInplaceArray<int, 128> bucketIndices;
            if (tree->root != BroadPhaseTree00142a40::Node::NO_CHILD) {
                collectBuckets(root, tree, query.aabb, bucketIndices);
            }
            for (int i = 0; i < bucketIndices.getSize(); i++) {
                const BroadPhaseTree00142a40::Bucket &bucket = tree->buckets[bucketIndices[i]];
                const int numEntries = bucket.numEntries;
                for (int j = 0; j < numEntries; j++) {
                    const hkAabb16 &entry = bucket.entries[j];
                    if (!entry.disjoint(query.aabb)) {
                        const u32 key = entry.getKey();
                        if (!query.filter ||
                            query.filter->FUN_00167be0(5, query.filterData, query.bodies[key])) {
                            bodyIdsOut.pushBack(key);
                        }
                    }
                }
            }
        }
    }
}

/* The words of a box in the 16-bit space as floats, not scaled. Three sites in FUN_00143940:
 * 0x143981, 0x143a10 with 0x143bea, 0x143d67. derived name. */
static inline void widenAabb(const hkAabb16 &aabbIn, hkAabb &aabbOut) /* derived name */
{
    const __m128i packed = _mm_load_si128(reinterpret_cast<const __m128i *>(&aabbIn));
    const __m128i zero = _mm_setzero_si128();
    aabbOut.min = _mm_cvtepi32_ps(_mm_unpacklo_epi16(packed, zero));
    aabbOut.max = _mm_cvtepi32_ps(_mm_unpackhi_epi16(packed, zero));
}

/* The ids as FUN_00143550 gives them, the trees walked with a larger box: a body in it whose box the
 * query's misses cuts the box given back on the axes that part the two (0x143d79, 0x143dac), so that
 * inside it the ids stay the same. */
// NONMATCHING: the base's 1,347 bytes, 270 of 292 instructions equal by the gate's compare (round
// 2452X's census; it holds the linker's form of the router's address equal). Left are registers,
// 0x143c74 to 0x143d22: the entry's minimum in eax
// for the base's r8d and its third word in r8d for ecx; every load and use is the base's.
void BroadPhaseLayers00142a40::FUN_00143940(const BroadPhaseAabbQuery &query,
                                            const hkAabb16 &outerAabb, hkAabb &validAabbOut,
                                            hkArray<int> &bodyIdsOut) const
{
    hkAabb validAabb;
    widenAabb(outerAabb, validAabb);
    for (u8 layer = 0; layer < numLayers; layer++) {
        if (!query.filter || query.filter->FUN_00167ad0(5, layer)) {
            const BroadPhaseTree00142a40 *tree = trees[layer];
            // read here and again in the test below, the query's box read between (0x143a0c, 0x143a40)
            const int root = tree->root;
            hkAabb queryAabb;
            widenAabb(query.aabb, queryAabb);
            hkInplaceArray<int, 128> bucketIndices;
            if (tree->root != BroadPhaseTree00142a40::Node::NO_CHILD) {
                collectBuckets(root, tree, outerAabb, bucketIndices);
            }
            for (int i = 0; i < bucketIndices.getSize(); i++) {
                const BroadPhaseTree00142a40::Bucket &bucket = tree->buckets[bucketIndices[i]];
                const int numEntries = bucket.numEntries;
                for (int j = 0; j < numEntries; j++) {
                    const hkAabb16 &entry = bucket.entries[j];
                    if (!entry.disjoint(outerAabb)) {
                        const u32 key = entry.getKey();
                        if (!query.filter ||
                            query.filter->FUN_00167be0(5, query.filterData, query.bodies[key])) {
                            if (!entry.disjoint(query.aabb)) {
                                bodyIdsOut.pushBack(key);
                            } else {
                                hkAabb entryAabb;
                                widenAabb(entry, entryAabb);
                                validAabb.min = _mm_blendv_ps(
                                    _mm_max_ps(validAabb.min, entryAabb.max), validAabb.min,
                                    _mm_cmple_ps(queryAabb.min, entryAabb.max));
                                validAabb.max = _mm_blendv_ps(
                                    _mm_min_ps(validAabb.max, entryAabb.min), validAabb.max,
                                    _mm_cmple_ps(entryAabb.min, queryAabb.max));
                            }
                        }
                    }
                }
            }
        }
    }
    validAabbOut = validAabb;
}

/* The least and the greatest of a vector's x, y and z, in x (0x1442c7 to 0x1442f0, 0x14432e to
 * 0x144341, and the second child's). derived names. */
static inline Vec4 horizontalMin3(const Vec4 &v) /* derived name */
{
    return _mm_min_ps(broadcast<2>(v), _mm_min_ps(broadcast<1>(v), broadcast<0>(v)));
}

static inline Vec4 horizontalMax3(const Vec4 &v) /* derived name */
{
    return _mm_max_ps(broadcast<2>(v), _mm_max_ps(broadcast<1>(v), broadcast<0>(v)));
}

/* Whether a ray in the 16-bit space meets each of a node's two boxes no farther than a fraction, and how
 * near. Both boxes at once: their lesser corners are widened ahead of the inverse direction's one load
 * (0x14427c), which so stands on the right of both products (0x1442bb, 0x144305), and their greater
 * corners behind it (on the left, 0x1442aa, 0x1442f4). The fraction comes by value: read through a
 * reference it is loaded ahead of the ray, where the base has it behind (0x144281). That the two boxes
 * are one test, and the fraction its value, is inferred from these places. derived name. */
static inline void castRayAabbs(const hkcdRay &ray, const hkAabb16 &aabb0, const hkAabb16 &aabb1,
                                Vec4 fraction, Vec4 &nearOut0, Vec4 &nearOut1, int &hitOut0,
                                int &hitOut1) /* derived name */
{
    const __m128i packed0 = _mm_load_si128(reinterpret_cast<const __m128i *>(&aabb0));
    const __m128i packed1 = _mm_load_si128(reinterpret_cast<const __m128i *>(&aabb1));
    const __m128i zero = _mm_setzero_si128();
    const Vec4 min0 = _mm_cvtepi32_ps(_mm_unpacklo_epi16(packed0, zero));
    const Vec4 min1 = _mm_cvtepi32_ps(_mm_unpacklo_epi16(packed1, zero));
    const Vec4 toMin0 = _mm_mul_ps(_mm_sub_ps(min0, ray.origin), ray.invDirection);
    const Vec4 toMin1 = _mm_mul_ps(_mm_sub_ps(min1, ray.origin), ray.invDirection);
    const Vec4 max0 = _mm_cvtepi32_ps(_mm_unpackhi_epi16(packed0, zero));
    const Vec4 max1 = _mm_cvtepi32_ps(_mm_unpackhi_epi16(packed1, zero));
    const Vec4 toMax0 = _mm_mul_ps(_mm_sub_ps(max0, ray.origin), ray.invDirection);
    const Vec4 toMax1 = _mm_mul_ps(_mm_sub_ps(max1, ray.origin), ray.invDirection);
    const Vec4 farthest0 = _mm_min_ps(horizontalMin3(_mm_max_ps(toMin0, toMax0)), fraction);
    const Vec4 farthest1 = _mm_min_ps(horizontalMin3(_mm_max_ps(toMin1, toMax1)), fraction);
    nearOut0 = _mm_max_ps(horizontalMax3(_mm_min_ps(toMin0, toMax0)), D_14b2060[2]);
    nearOut1 = _mm_max_ps(horizontalMax3(_mm_min_ps(toMin1, toMax1)), D_14b2060[2]);
    hitOut0 = _mm_ucomile_ss(nearOut0, farthest0);
    hitOut1 = _mm_ucomile_ss(nearOut1, farthest1);
}

/* A body's shape cast at, timed: the filter data a copy of its own, which the codec decodes into where
 * the context has one (the body's words are read ahead of the timer, 0x1447bc to 0x1447c9, and stored
 * behind it, 0x14481d to 0x14482a); the collector's fraction cut to the query's. derived name. */
static inline void castRayAtShape(const hknpCollisionQueryContext *queryContext,
                                  const hknpRayCastQuery &query, const hknpShape *targetShape,
                                  const hknpQueryFilterData &targetShapeFilterData,
                                  const hknpShapeQueryInfo &targetShapeInfo,
                                  hknpCollisionQueryCollector *collector) /* derived name */
{
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBegin("TtCastRay");
    hknpQueryFilterData filterData = targetShapeFilterData;
    if (queryContext->shapeTagCodec) {
        queryContext->shapeTagCodec->unknownVirtual5(1, targetShapeInfo.body, targetShape,
                                                     &filterData);
    }
    collector->earlyOut = _mm_min_ps(broadcast<3>(query.ray.direction), collector->earlyOut);
    targetShape->unknownVirtual23(queryContext, &query, &filterData, &targetShapeInfo, collector);
    stream.timerEnd("Et");
}

/* What the ray cast asks of a tree's walk: whether the ray meets a node's box before the fraction found
 * so far; a leaf's boxes four at a time, and the shape of each body met cast at in its own space. */
namespace
{
struct RayWalk00144170 /* derived name */
{
    void testNodes(const hkAabb16 &aabb0, const hkAabb16 &aabb1, Vec4 &near0, Vec4 &near1,
                   int &hit0, int &hit1) const /* derived name */
    {
        castRayAabbs(*ray, aabb0, aabb1, context->fraction, near0, near1, hit0, hit1);
    }

    bool processBucket(const BroadPhaseTree00142a40::Bucket &bucket) const; /* derived name */

    const hkcdRay *ray;
    RayCastContext00144a60 *context;
};
} // namespace

bool RayWalk00144170::processBucket(const BroadPhaseTree00142a40::Bucket &bucket) const
{
    hknpShapeQueryInfo targetInfo;
    /* The context's query by one address: the filter is read through the pointer the shape's cast
     * is given (0x144666, 0x144872). */
    hknpRayCastQuery &query = context->query;
    const int numEntries = bucket.numEntries;
    /* The last four boxes first, then from the front (0x144474 to 0x144480, 0x14491d). */
    int first = hkMath::max2(numEntries - 4, 0);
    for (int i = 0; i < numEntries; i += 4) {
        const __m128i *boxes = reinterpret_cast<const __m128i *>(&bucket.entries[first]);
        const __m128i box0 = _mm_load_si128(boxes);
        const __m128i box1 = _mm_load_si128(boxes + 1);
        const __m128i box2 = _mm_load_si128(boxes + 2);
        const __m128i box3 = _mm_load_si128(boxes + 3);
        const __m128i zero = _mm_setzero_si128();
        const __m128i min01 = _mm_unpacklo_epi16(box0, box1);
        const __m128i min23 = _mm_unpacklo_epi16(box2, box3);
        const __m128i max01 = _mm_unpackhi_epi16(box0, box1);
        const __m128i max23 = _mm_unpackhi_epi16(box2, box3);
        const __m128i minXY = _mm_unpacklo_epi32(min01, min23);
        const __m128i minZW = _mm_unpackhi_epi32(min01, min23);
        const __m128i maxXY = _mm_unpacklo_epi32(max01, max23);
        const __m128i maxZW = _mm_unpackhi_epi32(max01, max23);

        const Vec4 minX = _mm_cvtepi32_ps(_mm_unpacklo_epi16(minXY, zero));
        const Vec4 minY = _mm_cvtepi32_ps(_mm_unpackhi_epi16(minXY, zero));
        const Vec4 minZ = _mm_cvtepi32_ps(_mm_unpacklo_epi16(minZW, zero));
        const Vec4 maxX = _mm_cvtepi32_ps(_mm_unpacklo_epi16(maxXY, zero));
        const Vec4 maxY = _mm_cvtepi32_ps(_mm_unpackhi_epi16(maxXY, zero));
        const Vec4 maxZ = _mm_cvtepi32_ps(_mm_unpacklo_epi16(maxZW, zero));

        /* The ray of the context, not the argument (0x1444fc), read behind the words of all six
         * sides: each product has its difference on the left (0x144534 to 0x144594). */
        const Vec4 &origin = context->ray->origin;
        const Vec4 &inverse = context->ray->invDirection;
        const Vec4 toMinX =
            _mm_mul_ps(_mm_sub_ps(minX, broadcast<0>(origin)), broadcast<0>(inverse));
        const Vec4 toMinY =
            _mm_mul_ps(_mm_sub_ps(minY, broadcast<1>(origin)), broadcast<1>(inverse));
        const Vec4 toMinZ =
            _mm_mul_ps(_mm_sub_ps(minZ, broadcast<2>(origin)), broadcast<2>(inverse));
        const Vec4 toMaxX =
            _mm_mul_ps(_mm_sub_ps(maxX, broadcast<0>(origin)), broadcast<0>(inverse));
        const Vec4 toMaxY =
            _mm_mul_ps(_mm_sub_ps(maxY, broadcast<1>(origin)), broadcast<1>(inverse));
        const Vec4 toMaxZ =
            _mm_mul_ps(_mm_sub_ps(maxZ, broadcast<2>(origin)), broadcast<2>(inverse));
        const Vec4 farthest =
            _mm_min_ps(_mm_min_ps(_mm_max_ps(toMinX, toMaxX), context->fraction),
                       _mm_min_ps(_mm_max_ps(toMinY, toMaxY), _mm_max_ps(toMinZ, toMaxZ)));
        const Vec4 nearest =
            _mm_max_ps(_mm_max_ps(_mm_min_ps(toMinX, toMaxX), D_14b2060[2]),
                       _mm_max_ps(_mm_min_ps(toMinY, toMaxY), _mm_min_ps(toMinZ, toMaxZ)));
        int hits = _mm_movemask_ps(_mm_cmple_ps(nearest, farthest));
        if (hits) {
            for (int j = 0; j < 4; j++, hits >>= 1) {
                if (!(hits & 1) || j >= numEntries - i) {
                    continue;
                }
                const hknpBody &body = context->bodies[bucket.entries[first + j].getKey()];
                if (body.broadPhaseId == 0xffffffff) {
                    continue;
                }
                if (query.filter && !query.filter->FUN_00167be0(1, query.filterData, body)) {
                    continue;
                }
                query.ray.setOriginDirection(
                    transformInversePosition(body.transform, context->origin),
                    transformInverseDirection(body.transform, context->direction),
                    context->fraction);
                hknpQueryFilterData filterData;
                filterData.materialId = body.materialId;
                filterData.collisionFilterInfo = body.collisionFilterInfo;
                filterData.userData = body.userData;
                const hknpShape *shape = body.shape;
                targetInfo.body = &body;
                targetInfo.unknown8 = shape;
                targetInfo.shapeToWorld = &body.transform;
                castRayAtShape(context->queryContext, query, shape, filterData, targetInfo,
                               context->collector);
                context->fraction = context->collector->earlyOut;
                if (context->earlyOutHint && context->collector->unknownVirtual6()) {
                    return true;
                }
            }
        }
        first = i;
    }
    return false;
}

/* Down a tree from its root: the children whose boxes the query meets, the nearer first and the other
 * kept on the stack, and the query's work at each leaf, which ends the walk when it says so. The same
 * walk stands in line in FUN_00144170, FUN_00144c30, FUN_00145ad0 and FUN_001462a0 (0x144229, 0x14504f,
 * 0x145c97, 0x1465c7), each with a node's test and a leaf of its own. derived name. */
template <typename Query>
static void walkTree(const BroadPhaseTree00142a40 *tree, int root, const Query &query)
{
    typedef BroadPhaseTree00142a40::Node Node;

    if (tree->root == Node::NO_CHILD) {
        return;
    }
    hkInplaceArray<int, 128> stack;
    int nodeIndex = root;
    while (true) {
        const hkArray<Node> &nodes = tree->nodes.elements;
        const Node &node = nodes[nodeIndex];
        const int child0 = node.getChild(0);
        const int child1 = node.getChild(1);
        if (child1 != Node::NO_CHILD) {
            Vec4 near0;
            Vec4 near1;
            int hit0;
            int hit1;
            query.testNodes(nodes[child0].aabb, nodes[child1].aabb, near0, near1, hit0, hit1);
            if (hit0 & hit1) {
                if (_mm_ucomilt_ss(near0, near1)) {
                    nodeIndex = child0;
                    stack.pushBack(node.getChild(1));
                } else {
                    nodeIndex = child1;
                    stack.pushBack(node.getChild(0));
                }
                continue;
            }
            if (hit0) {
                nodeIndex = child0;
                continue;
            }
            if (hit1) {
                nodeIndex = child1;
                continue;
            }
        } else {
            if (query.processBucket(tree->buckets[child0])) {
                return;
            }
        }
        if (stack.getSize() == 0) {
            break;
        }
        nodeIndex = stack[stack.getSize() - 1];
        stack.popBack();
    }
}

/* A tree's ray cast, down the boxes the ray meets before the fraction found so far. */
void FUN_00144170(const BroadPhaseTree00142a40 *tree, int root, const hknpRayCastQuery *query,
                  const hkcdRay *ray, RayCastContext00144a60 *context,
                  hknpCollisionQueryCollector *collector)
{
    context->fraction = _mm_min_ps(broadcast<3>(query->ray.direction), collector->earlyOut);
    RayWalk00144170 walk;
    walk.ray = ray;
    walk.context = context;
    walkTree(tree, root, walk);
}

/* What a layer's shape cast runs in, one object on the stack (rbp - 0x560 to - 0x240; 0x144e29 to 0x144fde):
 * the cast's start and direction in world space, half the extents of the shape's box in the broad phase's
 * space, the fraction found so far, a query context over two triangles of its own, a copy of the query whose
 * ray is turned into each body's space (0x14544d to 0x145528), the ray in the broad phase's space, and what
 * the query's side of each cast is. derived names. */
namespace
{
struct ShapeCastContext00144c30 /* derived name */
{
    ShapeCastContext00144c30(const Vec4 &halfExtents_, const hknpShapeCastQuery &query_,
                             const hkcdRay *ray_, const hknpBody *bodies_,
                             hknpCollisionQueryCollector *collector_,
                             hknpCollisionQueryCollector *startPointCollector_)
        : halfExtents(halfExtents_), queryTriangle(0.0f), targetTriangle(0.0f),
          queryContext(reinterpret_cast<hknpTriangleShape *>(queryTriangle.buffer),
                       reinterpret_cast<hknpTriangleShape *>(targetTriangle.buffer)),
          query(query_), ray(ray_), bodies(bodies_), collector(collector_),
          startPointCollector(startPointCollector_)
    {
    }

    Vec4 origin;
    Vec4 direction;
    Vec4 halfExtents;
    Vec4 fraction;
    InplaceTriangle00078160 queryTriangle;
    InplaceTriangle00078160 targetTriangle;
    hknpCollisionQueryContext queryContext;
    hknpShapeCastQuery query;
    const hkcdRay *ray;
    const hknpBody *bodies;
    hknpCollisionQueryCollector *collector;
    hknpCollisionQueryCollector *startPointCollector;
    hknpShapeQueryInfo queryInfo;
};

/* What the shape cast asks of a tree's walk: whether the ray meets a node's box, grown by half the shape's,
 * before the fraction found so far, two boxes in one test as the ray cast's (0x1450fb to 0x1451c0 are
 * 0x1442c0 to 0x144380 register for register); a leaf's boxes one at a time, and the shape cast at the shape
 * of each body met. */
struct ShapeCastWalk00144c30 /* derived name */
{
    void testNodes(const hkAabb16 &aabb0, const hkAabb16 &aabb1, Vec4 &near0, Vec4 &near1,
                   int &hit0, int &hit1) const /* derived name */
    {
        const __m128i zero = _mm_setzero_si128();
        /* The greater corner first, the inverse the left operand of each product (0x1450cd to 0x1450f4,
         * 0x145116 to 0x145146); the second box's words are read behind the first's products (0x14510d). */
        const __m128i packed0 = _mm_load_si128(reinterpret_cast<const __m128i *>(&aabb0));
        const Vec4 max0 =
            _mm_add_ps(halfExtents, _mm_cvtepi32_ps(_mm_unpackhi_epi16(packed0, zero)));
        const Vec4 toMax0 = _mm_mul_ps(ray->invDirection, _mm_sub_ps(max0, ray->origin));
        const Vec4 min0 =
            _mm_sub_ps(_mm_cvtepi32_ps(_mm_unpacklo_epi16(packed0, zero)), halfExtents);
        const Vec4 toMin0 = _mm_mul_ps(ray->invDirection, _mm_sub_ps(min0, ray->origin));
        const __m128i packed1 = _mm_load_si128(reinterpret_cast<const __m128i *>(&aabb1));
        const Vec4 max1 =
            _mm_add_ps(halfExtents, _mm_cvtepi32_ps(_mm_unpackhi_epi16(packed1, zero)));
        const Vec4 toMax1 = _mm_mul_ps(ray->invDirection, _mm_sub_ps(max1, ray->origin));
        const Vec4 min1 =
            _mm_sub_ps(_mm_cvtepi32_ps(_mm_unpacklo_epi16(packed1, zero)), halfExtents);
        const Vec4 toMin1 = _mm_mul_ps(ray->invDirection, _mm_sub_ps(min1, ray->origin));
        const Vec4 farthest0 =
            _mm_min_ps(horizontalMin3(_mm_max_ps(toMin0, toMax0)), context->fraction);
        const Vec4 farthest1 =
            _mm_min_ps(horizontalMin3(_mm_max_ps(toMin1, toMax1)), context->fraction);
        near0 = _mm_max_ps(horizontalMax3(_mm_min_ps(toMin0, toMax0)), D_14b2060[2]);
        near1 = _mm_max_ps(horizontalMax3(_mm_min_ps(toMin1, toMax1)), D_14b2060[2]);
        hit0 = _mm_ucomile_ss(near0, farthest0);
        hit1 = _mm_ucomile_ss(near1, farthest1);
    }

    bool processBucket(const BroadPhaseTree00142a40::Bucket &bucket) const; /* derived name */

    Vec4 halfExtents;
    const hkcdRay *ray;
    ShapeCastContext00144c30 *context;
};
} // namespace

/* The query's shape cast at a body's, timed, as castRayAtShape() casts a ray at one: a query of its own
 * (0x14559d to 0x1455f9), the query's transform with its translation at the ray's start (0x145600 to
 * 0x145674) in an info of its own with no mask (0x14567c to 0x14570d), and behind the codec's two calls the
 * query's transform in the target's frame, as closestPointsAtShape() makes it (0x14578c to 0x145863). The
 * timer is named by the base (the string at 0x14c97d4, read). derived name. */
static inline void
castShapeAtShape(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &originalQuery,
                 const hknpShapeQueryInfo &originalQueryInfo, const hknpShape *targetShape,
                 const hknpQueryFilterData &targetShapeFilterData,
                 const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *collector,
                 hknpCollisionQueryCollector *startPointCollector) /* derived name */
{
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBegin("TtCastShape");
    hknpShapeCastQuery query = originalQuery;
    hkTransform queryToWorld = *originalQueryInfo.shapeToWorld;
    queryToWorld.translation = transformPosition(*targetShapeInfo.shapeToWorld, query.ray.origin);
    hknpShapeQueryInfo queryInfo(originalQueryInfo, HK_NULL);
    queryInfo.shapeToWorld = &queryToWorld;
    hknpQueryFilterData filterData = targetShapeFilterData;
    if (queryContext->shapeTagCodec) {
        queryContext->shapeTagCodec->unknownVirtual5(2, originalQueryInfo.body, originalQuery.shape,
                                                     &query.filterData);
        queryContext->shapeTagCodec->unknownVirtual5(2, targetShapeInfo.body, targetShape,
                                                     &filterData);
    }
    collector->earlyOut = _mm_min_ps(broadcast<3>(query.ray.direction), collector->earlyOut);
    /* Both transforms read from their infos again behind the codec's calls and the cut, as
     * closestPointsAtShape() reads them ahead of the same block: the source's pointer from its info at
     * 0x14578c, the target's from its info at 0x145798 (inferred: that rbp - 0x700 is the target info's
     * member and not a kept copy). */
    const hkTransform &target = *targetShapeInfo.shapeToWorld;
    const hkTransform &source = *originalQueryInfo.shapeToWorld;
    hkTransform queryToTarget;
    queryToTarget.translation = transformInverseDirection(target, source.translation);
    queryToTarget.rotation.col2 = transformInverseDirection(target, source.rotation.col2);
    queryToTarget.rotation.col1 = transformInverseDirection(target, source.rotation.col1);
    queryToTarget.rotation.col0 = transformInverseDirection(target, source.rotation.col0);
    queryToTarget.translation = transformInversePosition(target, source.translation);
    queryContext->dispatcher->FUN_00070d20(queryContext, query, queryInfo, *targetShape, filterData,
                                           targetShapeInfo, queryToTarget, false, collector,
                                           startPointCollector);
    stream.timerEnd("Et");
}

bool ShapeCastWalk00144c30::processBucket(const BroadPhaseTree00142a40::Bucket &bucket) const
{
    hknpShapeQueryInfo targetInfo;
    hknpShapeCastQuery &query = context->query;
    const int numEntries = bucket.numEntries;
    for (int i = 0; i < numEntries; i++) {
        const hkAabb16 &entry = bucket.entries[i];
        /* Both corners widened, then grown (0x1452b0 to 0x1452e4); the inverse the left operand of the
         * greater corner's product and the right of the lesser's (0x1452dc, 0x1452ec); the collector's
         * own fraction, not the context's (0x145312). */
        hkAabb aabb;
        widenAabb(entry, aabb);
        aabb.min = _mm_sub_ps(aabb.min, context->halfExtents);
        const hkcdRay &ray = *context->ray;
        const Vec4 toMin = _mm_mul_ps(_mm_sub_ps(aabb.min, ray.origin), ray.invDirection);
        aabb.max = _mm_add_ps(aabb.max, context->halfExtents);
        const Vec4 toMax = _mm_mul_ps(ray.invDirection, _mm_sub_ps(aabb.max, ray.origin));
        const Vec4 farthest =
            _mm_min_ps(horizontalMin3(_mm_max_ps(toMin, toMax)), context->collector->earlyOut);
        const Vec4 nearest = _mm_max_ps(horizontalMax3(_mm_min_ps(toMin, toMax)), D_14b2060[2]);
        if (!_mm_ucomile_ss(nearest, farthest)) {
            continue;
        }
        const hknpBody &body = context->bodies[entry.getKey()];
        /* Not the query's own body (0x145370 to 0x14537d: its id read at 0x14537a). */
        const hknpBody *queryBody = query.body;
        if (queryBody && body.id == queryBody->id) {
            continue;
        }
        if (query.filter) {
            if (queryBody && !query.filter->FUN_00167af0(2, queryBody->id, body.id)) {
                continue;
            }
            if (!query.filter->FUN_00167be0(2, query.filterData, body)) {
                continue;
            }
        }
        query.ray.setOriginDirection(transformInversePosition(body.transform, context->origin),
                                     transformInverseDirection(body.transform, context->direction),
                                     context->fraction);
        hknpQueryFilterData filterData;
        filterData.materialId = body.materialId;
        filterData.collisionFilterInfo = body.collisionFilterInfo;
        filterData.userData = body.userData;
        const hknpShape *shape = body.shape;
        targetInfo.body = &body;
        targetInfo.unknown8 = shape;
        targetInfo.shapeToWorld = &body.transform;
        castShapeAtShape(&context->queryContext, query, context->queryInfo, shape, filterData,
                         targetInfo, context->collector, context->startPointCollector);
        context->fraction = context->collector->earlyOut;
    }
    return false;
}

/* A shape's cast through the layers: the shape's box about its start (0x144cc3), grown by the query's word
 * at +0x64 where that is above zero (0x144cf2 to 0x144d18), taken into the broad phase's space (0x144d4b to
 * 0x144d78) as a ray from its centre (0x144d8e, 0x144db0) and half its extents (0x144dc3); then each layer's
 * tree the filter lets through walked, in a context made anew for the layer. */
// NONMATCHING: 3,743 B of 3,743; the entry from 0x144d4f to 0x144d96 and registers behind it
void BroadPhaseLayers00142a40::FUN_00144c30(const hknpShapeCastQuery &query,
                                            const hkTransform &transform, const hknpBody *bodies,
                                            const hknpWorld *world, const hkIntSpaceUtil &intSpace,
                                            hknpCollisionQueryCollector *collector,
                                            hknpCollisionQueryCollector *startPointCollector) const
{
    hkTransform queryToWorld;
    queryToWorld.rotation = transform.rotation;
    queryToWorld.translation = query.ray.origin;
    hkAabb aabb;
    query.shape->unknownVirtual7(reinterpret_cast<const Mat4 &>(queryToWorld), aabb);
    const Vec4 radius = _mm_max_ps(D_14b2060[2], _mm_set1_ps(query.unknown64));
    aabb.max = _mm_add_ps(radius, aabb.max);
    aabb.min = _mm_sub_ps(aabb.min, radius);
    /* The offset the left operand of each sum; the scale the right operand of the lesser corner's product
     * and the left of the greater's (0x144d4b to 0x144d78). */
    const Vec4 gridMin = _mm_mul_ps(_mm_add_ps(intSpace.bitOffsetLow, aabb.min), intSpace.bitScale);
    const Vec4 gridMax = _mm_mul_ps(intSpace.bitScale, _mm_add_ps(intSpace.bitOffsetLow, aabb.max));
    const Vec4 halfExtents = _mm_mul_ps(D_14b2060[18], _mm_sub_ps(gridMax, gridMin));
    hkcdRay ray;
    ray.setOriginDirection(_mm_mul_ps(D_14b2060[18], _mm_add_ps(gridMin, gridMax)),
                           _mm_mul_ps(intSpace.bitScale, query.ray.direction));
    for (u8 layer = 0; layer < numLayers; layer++) {
        if (!query.filter || query.filter->FUN_00167ad0(2, layer)) {
            const BroadPhaseTree00142a40 *tree = trees[layer];
            const int root = tree->root;
            ShapeCastContext00144c30 context(halfExtents, query, &ray, bodies, collector,
                                             startPointCollector);
            context.queryContext.dispatcher = world->collisionQueryDispatcher;
            context.queryContext.shapeTagCodec = reinterpret_cast<const hknpShapeTagCodec *>(
                static_cast<hknpWorldObject6c0 *>(world->object6b8));
            context.origin = query.ray.origin;
            context.direction = query.ray.direction;
            context.queryInfo.body = query.body;
            context.queryInfo.unknown8 = query.shape;
            context.queryInfo.shapeToWorld = &queryToWorld;
            context.fraction = _mm_min_ps(broadcast<3>(query.ray.direction), collector->earlyOut);
            ShapeCastWalk00144c30 walk;
            walk.halfExtents = halfExtents;
            walk.ray = &ray;
            walk.context = &context;
            walkTree(tree, root, walk);
        }
    }
}

/* The distance squared from a point to a box (0x145d50 to 0x145d6b, 0x145edd to 0x145ee9). derived name. */
static inline Vec4 distanceSquared(const hkAabb &aabb, const Vec4 &point) /* derived name */
{
    const Vec4 closest = _mm_max_ps(aabb.min, _mm_min_ps(aabb.max, point));
    const Vec4 offset = _mm_sub_ps(closest, point);
    return _mm_dp_ps(offset, offset, 0x7f);
}

/* What a layer's point query runs in, one object on the stack (0x145bab to 0x145c52): the greatest
 * distance squared, cut as bodies are found, and a query context over two triangles of its own.
 * derived names. */
namespace
{
struct PointQueryContext00145ad0 /* derived name */
{
    PointQueryContext00145ad0(const PointQuery0014a090 &query_, const hknpBody *bodies_,
                              hknpCollisionQueryCollector *collector_,
                              const hkIntSpaceUtil &intSpace_, const Vec4 &maxDistanceSquared_)
        : queryTriangle(0.0f), targetTriangle(0.0f),
          queryContext(reinterpret_cast<hknpTriangleShape *>(queryTriangle.buffer),
                       reinterpret_cast<hknpTriangleShape *>(targetTriangle.buffer)),
          query(&query_), bodies(bodies_), collector(collector_), intSpace(&intSpace_)
    {
        maxDistanceSquared = maxDistanceSquared_;
    }

    Vec4 maxDistanceSquared;
    InplaceTriangle00078160 queryTriangle;
    InplaceTriangle00078160 targetTriangle;
    hknpCollisionQueryContext queryContext;
    const PointQuery0014a090 *query;
    const hknpBody *bodies;
    hknpCollisionQueryCollector *collector;
    const hkIntSpaceUtil *intSpace;
};

/* What the point query asks of a tree's walk: whether a node's box is within the greatest distance; a
 * leaf's boxes one at a time, and the shape of each body met asked for its closest point. */
struct PointWalk00145ad0 /* derived name */
{
    int testNode(const hkAabb16 &aabb16, Vec4 &distanceSquaredOut) const /* derived name */
    {
        const __m128i packed = _mm_load_si128(reinterpret_cast<const __m128i *>(&aabb16));
        const __m128i zero = _mm_setzero_si128();
        /* The scale is read ahead of each corner's words (the left operand, 0x145d25, 0x145d44). */
        hkAabb aabb;
        aabb.min = _mm_sub_ps(
            _mm_mul_ps(intSpace->bitScaleInv, _mm_cvtepi32_ps(_mm_unpacklo_epi16(packed, zero))),
            intSpace->bitOffsetLow);
        aabb.max = _mm_sub_ps(
            _mm_mul_ps(intSpace->bitScaleInv, _mm_cvtepi32_ps(_mm_unpackhi_epi16(packed, zero))),
            intSpace->bitOffsetLow);
        aabb.min = _mm_sub_ps(aabb.min, D_14b2060[2]);
        aabb.max = _mm_add_ps(aabb.max, D_14b2060[2]);
        distanceSquaredOut = distanceSquared(aabb, query->position);
        return _mm_ucomile_ss(distanceSquaredOut, context->maxDistanceSquared);
    }

    void testNodes(const hkAabb16 &aabb0, const hkAabb16 &aabb1, Vec4 &near0, Vec4 &near1,
                   int &hit0, int &hit1) const /* derived name */
    {
        hit0 = testNode(aabb0, near0);
        hit1 = testNode(aabb1, near1);
    }

    bool processBucket(const BroadPhaseTree00142a40::Bucket &bucket) const; /* derived name */

    const PointQuery0014a090 *query;
    const hkIntSpaceUtil *intSpace;
    PointQueryContext00145ad0 *context;
};
} // namespace

/* A body's shape asked for a point's closest point, timed, as castRayAtShape() casts at one. derived
 * name. */
static inline void queryPointAtShape(const hknpCollisionQueryContext *queryContext,
                                     const PointQuery0014a090 &query, const hknpShape *targetShape,
                                     const hknpQueryFilterData &targetShapeFilterData,
                                     const hknpShapeQueryInfo &targetShapeInfo,
                                     hknpCollisionQueryCollector *collector) /* derived name */
{
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBegin("TtQueryPoint");
    hknpQueryFilterData filterData = targetShapeFilterData;
    if (queryContext->shapeTagCodec) {
        queryContext->shapeTagCodec->unknownVirtual5(3, targetShapeInfo.body, targetShape,
                                                     &filterData);
    }
    collector->earlyOut = _mm_min_ps(_mm_set1_ps(query.maxDistance), collector->earlyOut);
    targetShape->unknownVirtual24(queryContext, &query, &filterData, &targetShapeInfo, collector);
    stream.timerEnd("Et");
}

bool PointWalk00145ad0::processBucket(const BroadPhaseTree00142a40::Bucket &bucket) const
{
    hknpShapeQueryInfo targetInfo;
    const int numEntries = bucket.numEntries;
    for (int i = 0; i < numEntries; i++) {
        const hkAabb16 &entry = bucket.entries[i];
        /* Both corners widened, then scaled (the scale the right operand, 0x145ebf, 0x145ecf). */
        const hkIntSpaceUtil &space = *context->intSpace;
        hkAabb aabb;
        widenAabb(entry, aabb);
        aabb.min = _mm_sub_ps(_mm_mul_ps(aabb.min, space.bitScaleInv), space.bitOffsetLow);
        aabb.max = _mm_sub_ps(_mm_mul_ps(aabb.max, space.bitScaleInv), space.bitOffsetLow);
        if (!_mm_ucomile_ss(distanceSquared(aabb, context->query->position),
                            context->maxDistanceSquared)) {
            continue;
        }
        const hknpBody &body = context->bodies[entry.getKey()];
        if (context->query->filter &&
            !context->query->filter->FUN_00167be0(3, context->query->filterData, body)) {
            continue;
        }
        hknpQueryFilterData filterData;
        filterData.materialId = body.materialId;
        filterData.collisionFilterInfo = body.collisionFilterInfo;
        filterData.userData = body.userData;
        const hknpShape *shape = body.shape;
        targetInfo.body = &body;
        targetInfo.unknown8 = shape;
        targetInfo.shapeToWorld = &body.transform;
        queryPointAtShape(&context->queryContext, *context->query, shape, filterData, targetInfo,
                          context->collector);
        context->maxDistanceSquared =
            _mm_mul_ps(context->collector->earlyOut, context->collector->earlyOut);
    }
    return false;
}

/* A point's nearest bodies: each layer's tree the filter lets through walked, the nearer child first,
 * in a context made anew for the layer. */
void BroadPhaseLayers00142a40::FUN_00145ad0(const PointQuery0014a090 &query, const hknpBody *bodies,
                                            const hknpWorld *world, const hkIntSpaceUtil &intSpace,
                                            hknpCollisionQueryCollector *collector) const
{
    for (u8 layer = 0; layer < numLayers; layer++) {
        if (!query.filter || query.filter->FUN_00167ad0(4, layer)) {
            const BroadPhaseTree00142a40 *tree = trees[layer];
            const int root = tree->root;
            const Vec4 maxDistance =
                _mm_min_ps(_mm_set1_ps(query.maxDistance), collector->earlyOut);
            PointQueryContext00145ad0 context(query, bodies, collector, intSpace,
                                              _mm_mul_ps(maxDistance, maxDistance));
            context.queryContext.dispatcher = world->collisionQueryDispatcher;
            context.queryContext.shapeTagCodec = reinterpret_cast<const hknpShapeTagCodec *>(
                static_cast<hknpWorldObject6c0 *>(world->object6b8));
            PointWalk00145ad0 walk;
            walk.query = &query;
            walk.intSpace = &intSpace;
            walk.context = &context;
            walkTree(tree, root, walk);
        }
    }
}

/* What a layer's closest points query runs in, one object on the stack (0x1463a2 to 0x14648b): the query's
 * box as its centre and half its extents, the greatest distance squared, cut as bodies are found, and what
 * the query's side of each test is. derived names. */
namespace
{
struct ClosestPointsContext001462a0 /* derived name */
{
    ClosestPointsContext001462a0(const Vec4 &center_, const Vec4 &halfExtents_,
                                 const hknpClosestPointsQuery &query_, const hknpBody *bodies_,
                                 hknpCollisionQueryCollector *collector_,
                                 const hkIntSpaceUtil &intSpace_)
        : center(center_), halfExtents(halfExtents_), queryContext(HK_NULL), query(&query_),
          bodies(bodies_), collector(collector_), intSpace(&intSpace_)
    {
        maxDistanceSquared = _mm_mul_ps(collector->earlyOut, collector->earlyOut);
        gridCenter = _mm_mul_ps(_mm_add_ps(center, intSpace->bitOffsetLow), intSpace->bitScale);
    }

    Vec4 pad0; /* neither set nor read in 0x1462a0 */
    Vec4 center;
    Vec4 gridCenter; /* the centre in the 16-bit space (0x146482 to 0x14648b); not read here */
    Vec4 halfExtents;
    Vec4 maxDistanceSquared;
    hknpCollisionQueryContext *queryContext;
    const hknpClosestPointsQuery *query;
    const hknpBody *bodies;
    hknpCollisionQueryCollector *collector;
    hknpShapeQueryInfo queryInfo;
    const hkIntSpaceUtil *intSpace;
};

/* The context with two triangles and a query context over them, one object (rbp - 0x510 to - 0x240, no
 * gap at 0x146493, 0x1464a6 and 0x1464b9). Where it begins is inferred: the query copied below it
 * (0x14696d) ends at rbp - 0x510, and the first store is to rbp - 0x500 (0x1463aa). Its constructor sets
 * the query context and the query's side behind the triangles (0x1464e0 to 0x146527); that these are the
 * constructor's is inferred. derived names. */
struct ClosestPointsLayerContext001462a0 /* derived name */
{
    ClosestPointsLayerContext001462a0(const Vec4 &center, const Vec4 &halfExtents,
                                      const hknpClosestPointsQuery &query,
                                      const hkTransform &transform, const hknpBody *bodies,
                                      const hknpWorld *world,
                                      hknpCollisionQueryCollector *collector,
                                      const hkIntSpaceUtil &intSpace)
        : context(center, halfExtents, query, bodies, collector, intSpace), queryTriangle(0.0f),
          targetTriangle(0.0f),
          queryContext(reinterpret_cast<hknpTriangleShape *>(queryTriangle.buffer),
                       reinterpret_cast<hknpTriangleShape *>(targetTriangle.buffer))
    {
        context.queryContext = &queryContext;
        queryContext.dispatcher = world->collisionQueryDispatcher;
        queryContext.shapeTagCodec = reinterpret_cast<const hknpShapeTagCodec *>(
            static_cast<hknpWorldObject6c0 *>(world->object6b8));
        context.queryInfo.body = query.body;
        context.queryInfo.unknown8 = query.shape;
        context.queryInfo.shapeToWorld = &transform;
    }

    ClosestPointsContext001462a0 context;
    InplaceTriangle00078160 queryTriangle;
    InplaceTriangle00078160 targetTriangle;
    hknpCollisionQueryContext queryContext;
};

/* What the closest points query asks of a tree's walk: whether a node's box, grown by half the query's, is
 * within the greatest distance of its centre; a leaf's boxes one at a time, and the closest points to the
 * shape of each body met. */
struct ClosestPointsWalk001462a0 /* derived name */
{
    int testNode(const hkAabb16 &aabb16, Vec4 &distanceSquaredOut) const /* derived name */
    {
        const __m128i packed = _mm_load_si128(reinterpret_cast<const __m128i *>(&aabb16));
        const __m128i zero = _mm_setzero_si128();
        /* The scale the left operand (0x146645, 0x14665d), as in FUN_00145ad0's test. */
        hkAabb aabb;
        aabb.min = _mm_sub_ps(
            _mm_mul_ps(intSpace->bitScaleInv, _mm_cvtepi32_ps(_mm_unpacklo_epi16(packed, zero))),
            intSpace->bitOffsetLow);
        aabb.max = _mm_sub_ps(
            _mm_mul_ps(intSpace->bitScaleInv, _mm_cvtepi32_ps(_mm_unpackhi_epi16(packed, zero))),
            intSpace->bitOffsetLow);
        aabb.min = _mm_sub_ps(aabb.min, halfExtents);
        aabb.max = _mm_add_ps(aabb.max, halfExtents);
        distanceSquaredOut = distanceSquared(aabb, center);
        return _mm_ucomile_ss(distanceSquaredOut, context->maxDistanceSquared);
    }

    void testNodes(const hkAabb16 &aabb0, const hkAabb16 &aabb1, Vec4 &near0, Vec4 &near1,
                   int &hit0, int &hit1) const /* derived name */
    {
        hit0 = testNode(aabb0, near0);
        hit1 = testNode(aabb1, near1);
    }

    bool processBucket(const BroadPhaseTree00142a40::Bucket &bucket) const; /* derived name */

    Vec4 center;
    Vec4 halfExtents;
    const hkIntSpaceUtil *intSpace;
    ClosestPointsContext001462a0 *context;
};
} // namespace

/* The closest points between the query's shape and a body's, timed, as castRayAtShape() casts at one: a
 * query of its own (0x146961 to 0x1469a6), whose filter data the codec decodes into beside the target's,
 * and the query's transform in the target's frame, its four columns from the last to the first
 * (0x1469b4 to 0x146a5b), then the translation again less the target's (0x146a63). derived name. */
static inline void closestPointsAtShape(hknpCollisionQueryContext *queryContext,
                                        const hknpClosestPointsQuery &originalQuery,
                                        const hknpShapeQueryInfo &queryInfo,
                                        const hknpShape *targetShape,
                                        const hknpQueryFilterData &targetShapeFilterData,
                                        const hknpShapeQueryInfo &targetShapeInfo,
                                        hknpCollisionQueryCollector *collector) /* derived name */
{
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBegin("TtGetClosestPoints");
    hknpClosestPointsQuery query = originalQuery;
    const hkTransform &target = *targetShapeInfo.shapeToWorld;
    const hkTransform &source = *queryInfo.shapeToWorld;
    hkTransform queryToTarget;
    queryToTarget.translation = transformInverseDirection(target, source.translation);
    queryToTarget.rotation.col2 = transformInverseDirection(target, source.rotation.col2);
    queryToTarget.rotation.col1 = transformInverseDirection(target, source.rotation.col1);
    queryToTarget.rotation.col0 = transformInverseDirection(target, source.rotation.col0);
    queryToTarget.translation = transformInversePosition(target, source.translation);
    hknpQueryFilterData filterData = targetShapeFilterData;
    if (queryContext->shapeTagCodec) {
        queryContext->shapeTagCodec->unknownVirtual5(4, queryInfo.body, originalQuery.shape,
                                                     &query.filterData);
        queryContext->shapeTagCodec->unknownVirtual5(4, targetShapeInfo.body, targetShape,
                                                     &filterData);
    }
    collector->earlyOut = _mm_min_ps(_mm_set1_ps(query.maxDistance), collector->earlyOut);
    queryContext->dispatcher->FUN_00070ae0(queryContext, query, queryInfo, *targetShape, filterData,
                                           targetShapeInfo, queryToTarget, false, collector);
    stream.timerEnd("Et");
}

bool ClosestPointsWalk001462a0::processBucket(const BroadPhaseTree00142a40::Bucket &bucket) const
{
    hknpShapeQueryInfo targetInfo;
    const int numEntries = bucket.numEntries;
    for (int i = 0; i < numEntries; i++) {
        const hkAabb16 &entry = bucket.entries[i];
        /* Both corners widened, then scaled (the scale the right operand, 0x1467d8, 0x1467fc). */
        const hkIntSpaceUtil &space = *context->intSpace;
        hkAabb aabb;
        widenAabb(entry, aabb);
        aabb.min = _mm_sub_ps(_mm_mul_ps(aabb.min, space.bitScaleInv), space.bitOffsetLow);
        aabb.max = _mm_sub_ps(_mm_mul_ps(aabb.max, space.bitScaleInv), space.bitOffsetLow);
        aabb.min = _mm_sub_ps(aabb.min, context->halfExtents);
        /* Half the extents the left operand (0x146804). */
        aabb.max = _mm_add_ps(context->halfExtents, aabb.max);
        if (!_mm_ucomile_ss(distanceSquared(aabb, context->center), context->maxDistanceSquared)) {
            continue;
        }
        const hknpBody &body = context->bodies[entry.getKey()];
        /* Not the query's own body (0x14685d). */
        if (context->query->body && body.id == context->query->body->id) {
            continue;
        }
        if (context->query->filter) {
            if (context->query->body &&
                !context->query->filter->FUN_00167af0(4, context->query->body->id, body.id)) {
                continue;
            }
            if (!context->query->filter->FUN_00167be0(4, context->query->filterData, body)) {
                continue;
            }
        }
        hknpQueryFilterData filterData;
        filterData.materialId = body.materialId;
        filterData.collisionFilterInfo = body.collisionFilterInfo;
        filterData.userData = body.userData;
        const hknpShape *shape = body.shape;
        targetInfo.body = &body;
        targetInfo.unknown8 = shape;
        targetInfo.shapeToWorld = &body.transform;
        closestPointsAtShape(context->queryContext, *context->query, context->queryInfo, shape,
                             filterData, targetInfo, context->collector);
        context->maxDistanceSquared =
            _mm_mul_ps(context->collector->earlyOut, context->collector->earlyOut);
    }
    return false;
}

/* A shape's nearest bodies: each layer's tree the filter lets through walked, the nearer child first, in a
 * context made anew for the layer. */
void BroadPhaseLayers00142a40::FUN_001462a0(const hknpClosestPointsQuery &query,
                                            const hkTransform &transform, const hknpBody *bodies,
                                            const hknpWorld *world, const hkIntSpaceUtil &intSpace,
                                            hknpCollisionQueryCollector *collector) const
{
    hkAabb aabb;
    query.shape->unknownVirtual7(reinterpret_cast<const Mat4 &>(transform), aabb);
    const Vec4 center = _mm_mul_ps(D_14b2060[18], _mm_add_ps(aabb.min, aabb.max));
    const Vec4 halfExtents = _mm_mul_ps(D_14b2060[18], aabb.getExtents());
    for (u8 layer = 0; layer < numLayers; layer++) {
        if (!query.filter || query.filter->FUN_00167ad0(4, layer)) {
            const BroadPhaseTree00142a40 *tree = trees[layer];
            const int root = tree->root;
            ClosestPointsLayerContext001462a0 layerContext(center, halfExtents, query, transform,
                                                           bodies, world, collector, intSpace);
            const Vec4 maxDistance =
                _mm_min_ps(_mm_set1_ps(query.maxDistance), collector->earlyOut);
            layerContext.context.maxDistanceSquared = _mm_mul_ps(maxDistance, maxDistance);
            ClosestPointsWalk001462a0 walk;
            walk.center = center;
            walk.halfExtents = halfExtents;
            walk.intSpace = &intSpace;
            walk.context = &layerContext.context;
            walkTree(tree, root, walk);
        }
    }
}
