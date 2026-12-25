/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived name: the thread's queues are asked in its semaphore's order for a
 * job. The one taken is offered to the pop function, which may leave the rest
 * of it to go back in front (its answer 1). Without a job: a thread waits at
 * its semaphore while jobs run or are queued, and everything is over (2) when
 * no job type of the mask is left. Every way out leaves the lock. */
int hkJobQueue::FUN_00005020(int queueId, DynamicData *data, int waitStatus, JobQueueEntry &jobOut)
{
    int threadNumber = D_16dc068;
    const s8 *nextQueueId =
        queueOrder[threadNumber ? threadSemaphoreIndex[threadNumber] : firstThreadSemaphoreIndex];

    int jobQueueId = -1;
    for (; *nextQueueId >= 0; nextQueueId++) {
        int id = *nextQueueId;
        hkQueue<JobQueueEntry> &queue = data->jobQueues[id];
        if (queue.getSize() == 0) {
            continue;
        }

        JobQueueEntry job;
        queue.dequeue(job);
        if (popJobFunc(*this, data, job, jobOut) == 1) {
            queue.enqueueInFront(job);
            releaseWaitingThread(id, data);
        }
        data->numActiveJobs[job.jobType]++;
        jobQueueId = id;
        break;
    }

    if (queueId != -1 && jobQueueId != queueId) {
        releaseWaitingThread(queueId, data);
    }

    if (jobQueueId >= 0) {
        criticalSection.leave();
        return 0;
    }

    int numJobs = 0;
    for (int i = cpuQueuesBegin; i < cpuQueuesEnd; i++) {
        numJobs += data->jobQueues[i].getSize();
    }
    if (numJobs == 0) {
        /* The job types that run or are queued. */
        int jobTypes = 0;
        for (int i = 0; i < numCustomJobTypes; i++) {
            bool isActive = data->numActiveJobs[i] > 0 ||
                            data->jobQueues[jobTypeQueuesBegin + i].getSize() != 0;
            jobTypes |= isActive << i;
        }

        if ((data->jobTypesMask & jobTypes) == 0) {
            if (D_16dc068 == 0) {
                if (jobTypes == 0) {
                    releaseAllWaitingThreads(data);
                }
                criticalSection.leave();
                return 2;
            }
            /* Thread 0 has nothing left to wait for. */
            if (data->numThreadsWaiting[threadSemaphoreIndex[0]] != 0) {
                data->numThreadsWaiting[threadSemaphoreIndex[0]]--;
                waitingThreadSemaphores[threadSemaphoreIndex[0]]->FUN_0001a4a0(1);
            }
        }

        if (jobTypes == 0 && data->unknown24 != 1) {
            releaseAllWaitingThreads(data);
            criticalSection.leave();
            return 2;
        }
    }

    if (waitStatus == 1) {
        criticalSection.leave();
        return 1;
    }

    int semaphoreIndex = threadSemaphoreIndex[D_16dc068];
    data->numThreadsWaiting[semaphoreIndex]++;
    criticalSection.leave();
    D_16dc078->timerBegin("TtNoJobAvailable");
    waitingThreadSemaphores[semaphoreIndex]->FUN_0001a490();
    D_16dc078->timerEnd("Et");
    return -1;
}
