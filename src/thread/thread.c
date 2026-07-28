#include <stdlib.h>
#include <pthread.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../logger/logger.h"

#include "thread.h"

#define SUCCESS             0

typedef struct ThreadImpl ThreadImpl;

struct ThreadImpl {

    Thread base;

    pthread_t tId;

    Runner runner;

    Object *param;
};

extern Logger logger;

static void startThread(Thread *this);

static void cancelThread(Thread *this);

Thread* createThread(Runner runner, Object *param) {
    ThreadImpl *impl = (ThreadImpl*)allocate(sizeof(ThreadImpl));

    impl->base.startThread = startThread;
    impl->base.cancelThread = cancelThread;
    impl->runner = runner;
    impl->param = param;
    
    return (Thread*)impl;
}

static void startThread(Thread *this) {
    ThreadImpl *thisImpl = (ThreadImpl*)this;
    int status = pthread_create(&thisImpl->tId, NULL, thisImpl->runner, thisImpl->param); 
    if (status != SUCCESS) {
        logger.fatal("can not initialize and start thread with pthread_create funcation!");
        exit(EXIT_FAILURE);
    }
}

static void cancelThread(Thread *this) {
    ThreadImpl *thisImpl = (ThreadImpl*)this;
    Object *result;
    pthread_cancel(thisImpl->tId);
    pthread_join(thisImpl->tId, &result);
}

