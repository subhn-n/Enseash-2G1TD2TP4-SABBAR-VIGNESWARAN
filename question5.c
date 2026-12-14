#include "question5.h"

#define MS_PER_SECOND 1000L
#define NS_PER_SECOND 1000000000L
#define NS_PER_MS 1000000L

long calculateExecutionTime(struct timespec start, struct timespec end)
{
    long seconds = end.tv_sec - start.tv_sec;
    long nanoseconds = end.tv_nsec - start.tv_nsec;

    if (nanoseconds < 0)
    {
        seconds--;
        nanoseconds += NS_PER_SECOND;
    }

    return seconds * MS_PER_SECOND + (nanoseconds / NS_PER_MS);
}
