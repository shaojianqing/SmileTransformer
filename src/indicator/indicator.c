#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../thread/thread.h"

#include "indicator.h"

#define COUNTER_LIMIT   32

#define RUNNING         1
#define TERMINATING     2

typedef struct IndicatorImpl IndicatorImpl;

struct IndicatorImpl {

    Indicator base;

    Thread *thread;

    char *message;

    int state;
};

static Object* runner(Object *param);

static void startRunning(Indicator *this, char *message);

static void stopRunning(Indicator *this, char *messgae);

Indicator *createIndicator() {
    IndicatorImpl *impl = (IndicatorImpl*)allocate(sizeof(IndicatorImpl));
    if (impl != NULL) {
        impl->base.startRunning = startRunning;
        impl->base.stopRunning = stopRunning;
    }
    return (Indicator*)impl;
}

static void startRunning(Indicator *this, char *message) {
    IndicatorImpl *thisImpl = (IndicatorImpl*)this;
    thisImpl->message = message;
    thisImpl->thread = createThread(runner, thisImpl);
    thisImpl->thread->startThread(thisImpl->thread);
}

static void stopRunning(Indicator *this, char *messgae) {
    IndicatorImpl *thisImpl = (IndicatorImpl*)this;
    thisImpl->state = TERMINATING;
    thisImpl->thread->cancelThread(thisImpl->thread);
    printf("\n[%s]\n", messgae);
}

static Object* runner(Object *param) {
    IndicatorImpl *thisImpl = (IndicatorImpl*)param;
    thisImpl->state = RUNNING;
    printf("[%s]", thisImpl->message);

    int counter = 0;
    while(thisImpl->state == RUNNING) {
        if (counter < COUNTER_LIMIT) {
            printf("|");
            sleep(1);
            counter++;
        } else {
            printf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
            printf("                                                                ");
            printf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
            printf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
            counter = 0;
        }
        fflush(stdout);
    }
    return NULL;
}