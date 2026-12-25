/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived name: the queues numbered, the order each group of threads asks them
 * in, and a semaphore for each group. A setup of one thread's own takes the
 * thread out of its group: its order is the setup's queue, then the group's.
 * Thread 0 gets a semaphore of its own when another thread shares its. */
void hkJobQueue::FUN_000058b0()
{
    int numThreadQueues = hwSetup.threadIds.getSize();
    numCustomJobSetups = unknown318.getSize();
    if (numThreadQueues == 0) {
        numThreadQueues = 1;
    }

    if (hwSetup.unknown4) {
        threadQueuesBegin = 0;
    } else {
        threadQueuesBegin = numCustomJobTypes;
    }
    customQueuesBegin = threadQueuesBegin + numThreadQueues;
    jobTypeQueuesBegin = customQueuesBegin + numCustomJobSetups;
    numJobQueues = jobTypeQueuesBegin + numCustomJobTypes;

    for (int i = threadQueuesBegin; i < customQueuesBegin; i++) {
        data->jobQueues[i].setCapacity(128);
    }
    cpuQueuesBegin = threadQueuesBegin;
    cpuQueuesEnd = jobTypeQueuesBegin;

    if (hwSetup.threadIds.getSize() == 0) {
        for (int i = 0; i < hwSetup.numCpuThreads; i++) {
            threadSemaphoreIndex[i] = threadQueuesBegin;
        }
    }

    for (int i = 0; i < numThreadQueues; i++) {
        int queueId = threadQueuesBegin + i;
        s8 *order = queueOrder[queueId];
        *order++ = queueId;
        for (int j = 0; j < numCustomJobTypes; j++) {
            *order++ = jobTypeQueuesBegin + j;
        }
        if (hwSetup.unknown0 == 0) {
            for (int j = 0; j < numCustomJobTypes; j++) {
                *order++ = j;
            }
        }
        for (int j = 0; j < numCustomJobSetups; j++) {
            *order++ = customQueuesBegin + j;
        }
        *order = -1;
    }

    for (int i = 0; i < numCustomJobSetups; i++) {
        customJobSetups[i].jobType = unknown318[i].jobType;
        customJobSetups[i].jobSubType = unknown318[i].jobSubType;
        customJobSetups[i].queueId = customQueuesBegin + i;

        int threadNumber = unknown318[i].threadNumber;
        int groupIndex = threadSemaphoreIndex[threadNumber];
        threadSemaphoreIndex[threadNumber] = customJobSetups[i].queueId;

        int queueId = customQueuesBegin + i;
        s8 *order = queueOrder[queueId];
        *order++ = queueId;
        /* The group's order without the setup's own queue. A number is read ahead
         * of the loop (0x5af4) and at its end (0x5b25), where the skipped number and
         * the stored one both come; the place read next is counted from the row's
         * second (0x5a6f, 0x5b00) and stepped on the way back alone (0x5b10). */
        s8 groupQueueId = queueOrder[groupIndex][0];
        for (int j = 1; groupQueueId != -1; j++) {
            if (groupQueueId != customJobSetups[i].queueId) {
                *order++ = groupQueueId;
            }
            groupQueueId = queueOrder[groupIndex][j];
        }
        *order = -1;
    }

    int numSemaphores = jobTypeQueuesBegin;
    firstThreadSemaphoreIndex = threadSemaphoreIndex[0];
    for (int i = 1; i < hwSetup.numCpuThreads; i++) {
        if (threadSemaphoreIndex[i] == firstThreadSemaphoreIndex) {
            threadSemaphoreIndex[0] = numSemaphores;
            numSemaphores++;
            break;
        }
    }

    if (unknown80) {
        for (int i = threadQueuesBegin; i < numWaitingThreadSemaphores; i++) {
            delete waitingThreadSemaphores[i];
            waitingThreadSemaphores[i] = HK_NULL;
        }
    }
    numWaitingThreadSemaphores = numSemaphores;
    for (int i = 0; i < numWaitingThreadSemaphores; i++) {
        data->numThreadsWaiting[i] = 0;
        if (i >= threadQueuesBegin) {
            waitingThreadSemaphores[i] = new hkSemaphore(0, 1000, 0);
        }
    }
    unknown80 = true;
}
