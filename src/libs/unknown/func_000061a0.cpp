/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived name: under the queue's lock the old job is finished: a new job it
 * makes goes to its queue, in front or behind, and its type has one running
 * job less; then the next job is asked for, again while the answer is -1
 * (FUN_00005020 leaves the lock). */
int hkJobQueue::FUN_000061a0(const hkJobQueueJob *oldJob, JobQueueEntry &jobOut, int waitStatus)
{
    ThreadBuffer &stream = *D_16dc078;
    stream.timerBegin("TtGetNextJob");

    int jobStatus;
    int nextStatus;
    do {
        criticalSection.enter();
        DynamicData *dynamicData = data;
        int queueId = -1;
        if (oldJob) {
            NewJob newJob;
            if (finishJobFunc(*this, dynamicData, *oldJob, &newJob) == 0) {
                queueId = getQueueId(newJob.job);
                hkQueue<JobQueueEntry> &queue = dynamicData->jobQueues[queueId];
                if (newJob.priority == 0) {
                    queue.enqueueInFront(newJob.job);
                } else {
                    queue.enqueue(newJob.job);
                }
            }
            dynamicData->numActiveJobs[oldJob->jobType]--;
        }
        nextStatus = FUN_00005020(queueId, dynamicData, waitStatus, jobOut);
        oldJob = HK_NULL;
        if (nextStatus != -1) {
            jobStatus = nextStatus;
        }
    } while (nextStatus == -1);

    stream.timerEnd("Et");
    return jobStatus;
}
