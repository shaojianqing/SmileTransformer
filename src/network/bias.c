#include <stdlib.h>

#include "../common/common.h"
#include "../memory/memory.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"
#include "../generator/generator.h"

#include "bias.h"
#include "vector.h"

typedef struct BiasImpl {

    Bias base;

    float *elements;

    int count;

} BiasImpl;

static int getElementCount(Bias *this);

static void subBias(Bias *this, Bias *target);

static void copyBias(Bias *this, Vector *target);

static void mulNumber(Bias *this, float number);

static float getValue(Bias *this, int index);

static void setValue(Bias *this, int index, float value);

static Exception MemoryAllocException = {MemoryAllocExceptionType};

Bias* createBias(int dimensionCount, Generator generator) {
    BiasImpl *impl = (BiasImpl*)allocate(sizeof(BiasImpl));
    if (impl != NULL) {

        impl->base.subBias = subBias;
        impl->base.copyBias = copyBias;
        impl->base.getElementCount = getElementCount;
        impl->base.mulNumber = mulNumber;
        impl->base.getValue = getValue;
        impl->base.setValue = setValue;

        impl->elements = (float *)allocate(sizeof(float)*dimensionCount);
        impl->count = dimensionCount;

        if (generator != NULL) {
            for (int i=0;i<dimensionCount;++i) {
                impl->elements[i] = generator();
            }
        }
    } else {
        throw(&MemoryAllocException, "can not allocate memory for bias creation.");
    }
    return (Bias*)impl;
}

void releaseBias(Bias *this) {
    if (this != NULL) {
        BiasImpl *thisImpl = (BiasImpl*)this;
        release(thisImpl->elements);
        release(thisImpl);
    }
}

static int getElementCount(Bias *this) {
    if (this != NULL) {
        BiasImpl *thisImpl = (BiasImpl*)this;
        return thisImpl->count;
    }
    return 0;
}

static void subBias(Bias *this, Bias *target) {
    
    assertNotNull(this, "bias instance is null for copy from vector operation!");
    assertNotNull(target, "bias instance is null for copy from vector operation!");

    BiasImpl *thisImpl = (BiasImpl*)this;
    BiasImpl *targetImpl = (BiasImpl*)target;

    assertDataMatch(thisImpl->count, targetImpl->count, "bias does not match for addition operation!");

    for (int i=0;i<thisImpl->count;++i) {
        float thisValue = thisImpl->elements[i];
        float targetValue = targetImpl->elements[i];
        thisImpl->elements[i] = thisValue - targetValue;
    }
}

static void copyBias(Bias *this, Vector *target) {

    assertNotNull(this, "bias instance is null for copy from vector operation!");
    assertNotNull(target, "vector instance is null for copy from vector operation!");

    assertDataMatch(this->getElementCount(this), target->getElementCount(target), "bias and vector does not match for copy from vector operation!");

    for (int i=0;i<this->getElementCount(this);++i) {
        float vectorValue = target->getValue(target, i);
        this->setValue(this, i, vectorValue);
    }
}

static void mulNumber(Bias *this, float number) {

    assertNotNull(this, "bias instance is null for number multiplication operation!");

    BiasImpl *thisImpl = (BiasImpl*)this;
    for (int i=0;i<thisImpl->count;++i) {
        float value = thisImpl->elements[i];
        thisImpl->elements[i] = value * number;
    }
}

static float getValue(Bias *this, int index) {
    if (index < this->getElementCount(this)) {
        BiasImpl *thisImpl = (BiasImpl*)this;
        return thisImpl->elements[index];
    }
    return 0.0;
}

static void setValue(Bias *this, int index, float value) {
    if (index < this->getElementCount(this)) {
        BiasImpl *thisImpl = (BiasImpl*)this;
        thisImpl->elements[index] = value;
    }
}
