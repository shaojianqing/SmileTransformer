#include <stdlib.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../datatype/datatype.h"

#include "queue.h"

typedef struct QueueImpl {

    Queue base;

    int elementCapacity;

    int currentIndex;

    Object **dataList;

    CompareFunc comparator;

} QueueImpl;

static bool push(Queue *this, Object *object);

static bool adjust(Queue *this, Object *object, int queueIndex);

static Object* offer(Queue *this);

static bool isEmpty(Queue *this);

static int getQueueCount(Queue *this);

static bool resizeQueue(QueueImpl *this);

Queue *createPriorityQueue(CompareFunc comparator, int initialCapacity) {
    QueueImpl *impl = (QueueImpl*)allocate(sizeof(QueueImpl));
    if (impl != NULL) {
        impl->base.push = push;
        impl->base.offer = offer;
        impl->base.adjust = adjust;
         impl->base.isEmpty = isEmpty;
        impl->base.getQueueCount = getQueueCount;

        impl->comparator = comparator;
        impl->elementCapacity = initialCapacity;
        impl->currentIndex = 0;
        impl->dataList = (Object **)allocate(sizeof(Object *)*initialCapacity);
        if (impl->dataList == NULL) {
            release(impl);
            return NULL;
        }
    }
    return (Queue *)impl;
}

static bool push(Queue *this, Object *object) {
    QueueImpl *thisImpl = (QueueImpl*)this;

    if (thisImpl->currentIndex == thisImpl->elementCapacity) {
        bool success = resizeQueue(thisImpl);
        if (!success) {
            return false;
        }
    }

    int childIndex = thisImpl->currentIndex;
    thisImpl->dataList[childIndex] = object;
    while(true) {
        if (childIndex == 0) {
            break;
        }

        int parentIndex = (childIndex - 1)/2;
        Object *parent = thisImpl->dataList[parentIndex];
        Object *child = thisImpl->dataList[childIndex];
        if (thisImpl->comparator(child, parent) > 0) {
            thisImpl->dataList[parentIndex] = child;
            thisImpl->dataList[childIndex] = parent;
            childIndex = parentIndex;
        } else {
            break;
        }
    }
    thisImpl->currentIndex++;
    return true;
}

static bool adjust(Queue *this, Object *object, int queueIndex) {
    return true;
}

static Object* offer(Queue *this) {
    QueueImpl *thisImpl = (QueueImpl*)this;
    if (thisImpl->currentIndex <= 0) {
        return NULL;
    }

    Object *result = thisImpl->dataList[0];
    Object *last = thisImpl->dataList[thisImpl->currentIndex - 1];
    thisImpl->dataList[0] = last;
    while(true) {
        int parentIndex = 0;
        int childIndex1 = (2 * parentIndex) + 1;
        int childIndex2 = (2 * parentIndex) + 2;

        Object *parent = thisImpl->dataList[parentIndex];
        Object *child1 = thisImpl->dataList[childIndex1];
        Object *child2 = thisImpl->dataList[childIndex2];

        if (thisImpl->comparator(child1, parent) > 0) {
            thisImpl->dataList[parentIndex] = child1;
            thisImpl->dataList[childIndex1] = parent;
            parentIndex = childIndex1;
        } else if (thisImpl->comparator(child2, parent) > 0) {
            thisImpl->dataList[parentIndex] = child2;
            thisImpl->dataList[childIndex2] = parent;
            parentIndex = childIndex2;
        } else {
            break;
        }
    }
    thisImpl->dataList[thisImpl->currentIndex - 1] = NULL;
    thisImpl->currentIndex--;
    return result;
}

static int getQueueCount(Queue *this) {
    QueueImpl *thisImpl = (QueueImpl*)this;
    return thisImpl->currentIndex;
}

static bool isEmpty(Queue *this) {
    QueueImpl *thisImpl = (QueueImpl*)this;
    return (thisImpl->currentIndex == 0);
}

static bool resizeQueue(QueueImpl *this) {
    Object **originDataList = this->dataList;
    this->elementCapacity *= 2;
    this->dataList = allocate(this->elementCapacity);
    if (this->dataList == NULL) {
        this->dataList = originDataList;
        return false;
    }

    for (int i=0;i<=this->currentIndex;++i) {
        this->dataList[i] = originDataList[i];
    }
    release(originDataList);
    return true;
}