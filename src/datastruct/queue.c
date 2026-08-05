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

    IndexGetter indexGetter;

    IndexSetter indexSetter;

} QueueImpl;

static int push(Queue *this, Object *object);

static Object* poll(Queue *this);

static bool adjust(Queue *this, Object *object);

static bool isEmpty(Queue *this);

static int getQueueCount(Queue *this);

static bool resizeQueue(QueueImpl *this);

static bool heapUp(QueueImpl *this, int queueIndex);

static bool heapDown(QueueImpl *this, int queueIndex);

static void swapQueueElement(QueueImpl *this, int index1, int index2);

Queue *createIndexedPriorityQueue(CompareFunc comparator, 
                                  IndexGetter indexGetter, IndexSetter indexSetter, int initialCapacity) {
    QueueImpl *impl = (QueueImpl*)allocate(sizeof(QueueImpl));
    if (impl != NULL) {
        impl->base.push = push;
        impl->base.poll = poll;
        impl->base.adjust = adjust;
        impl->base.isEmpty = isEmpty;
        impl->base.getQueueCount = getQueueCount;

        impl->comparator = comparator;
        impl->indexGetter = indexGetter;
        impl->indexSetter = indexSetter;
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

static int push(Queue *this, Object *object) {
    QueueImpl *thisImpl = (QueueImpl*)this;

    if (thisImpl->currentIndex == thisImpl->elementCapacity) {
        bool success = resizeQueue(thisImpl);
        if (!success) {
            return -1;
        }
    }

    int childIndex = thisImpl->currentIndex;
    thisImpl->dataList[childIndex] = object;
    thisImpl->indexSetter(object, childIndex);
    thisImpl->currentIndex++;
    while(true) {
        if (childIndex == 0) {
            break;
        }

        int parentIndex = (childIndex - 1)/2;
        Object *parent = thisImpl->dataList[parentIndex];
        Object *child = thisImpl->dataList[childIndex];
        if (thisImpl->comparator(child, parent) > 0) {
            swapQueueElement(thisImpl, parentIndex, childIndex);
            childIndex = parentIndex;
        } else {
            break;
        }
    }
    return thisImpl->indexGetter(object);;
}

static Object* poll(Queue *this) {
    QueueImpl *thisImpl = (QueueImpl*)this;
    if (thisImpl->currentIndex <= 0) {
        return NULL;
    }

    Object *result = thisImpl->dataList[0];
    thisImpl->indexSetter(result, -1);

    Object *last = thisImpl->dataList[thisImpl->currentIndex - 1];
    thisImpl->dataList[0] = last;
    thisImpl->currentIndex--;

    if (thisImpl->currentIndex > 0) {
        heapDown(thisImpl, 0);
    }
    thisImpl->dataList[thisImpl->currentIndex] = NULL;
    return result;
}

static bool adjust(Queue *this, Object *object) {
    QueueImpl *thisImpl = (QueueImpl*)this;
    int queueIndex = thisImpl->indexGetter(object);
    if(queueIndex < 0 || queueIndex >= thisImpl->currentIndex) {
        return false;
    }

    Object *adjustObject = thisImpl->dataList[queueIndex];
    if (object != adjustObject) {
        return false;
    }

    bool heapChangeUp = heapUp(thisImpl, queueIndex);
    if (heapChangeUp) {
        return true;
    } else {
        return heapDown(thisImpl, queueIndex);
    }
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
    this->dataList = allocate(sizeof(Object *)*this->elementCapacity);
    if (this->dataList == NULL) {
        this->dataList = originDataList;
        return false;
    }

    for (int i=0;i<this->currentIndex;i++) {
        this->dataList[i] = originDataList[i];
    }
    release(originDataList);
    return true;
}

static bool heapUp(QueueImpl *this, int queueIndex) {
    int childIndex = queueIndex;
    bool heapChanged = false;
    while (true) {
        if (childIndex == 0) {
            break;
        }

        int parentIndex = (childIndex - 1)/2;
        Object *parent = this->dataList[parentIndex];
        Object *child = this->dataList[childIndex];
        if (this->comparator(child, parent) > 0) {
            swapQueueElement(this, parentIndex, childIndex);
            childIndex = parentIndex;
            heapChanged = true;
        } else {
            break;
        }
    }
    return heapChanged;
}

static bool heapDown(QueueImpl *this, int queueIndex) {
    int parentIndex = queueIndex;
    int currentIndex = this->currentIndex;
    bool heapChanged = false;
    while(true) {
        int leftChildIndex = (2 * parentIndex) + 1;
        int rightChildIndex = (2 * parentIndex) + 2;

        int largestIndex = parentIndex;
        Object *parent = this->dataList[parentIndex];
        Object *largest = this->dataList[largestIndex];
        if (leftChildIndex < currentIndex) {
            Object *leftChild = this->dataList[leftChildIndex];
            if (this->comparator(leftChild, largest) > 0) {
                largestIndex = leftChildIndex;
            }
        }

        largest = this->dataList[largestIndex];
        if (rightChildIndex < currentIndex) {
            Object *rightChild = this->dataList[rightChildIndex];
            if (this->comparator(rightChild, largest) > 0) {
                largestIndex = rightChildIndex;
            }
        }

        if (largestIndex == parentIndex) {
            break;
        }

        swapQueueElement(this, parentIndex, largestIndex);
        parentIndex = largestIndex;
        heapChanged = true;
    }
    return heapChanged;
}

static void swapQueueElement(QueueImpl *this, int index1, int index2) {
    Object *object1 = this->dataList[index1];
    Object *object2 = this->dataList[index2];

    this->dataList[index1] = object2;
    this->dataList[index2] = object1;

    this->indexSetter(this->dataList[index1], index1);
    this->indexSetter(this->dataList[index2], index2);
}