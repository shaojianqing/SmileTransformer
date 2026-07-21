#include <stdlib.h>
#include <math.h>

#include "../common/common.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"
#include "../generator/generator.h"

#include "bias.h"
#include "vector.h"
#include "activator.h"

#define RELU_FACTOR            0.01f


static Vector* sigmoidActivate(Vector *this);

static Vector* softmaxActivate(Vector *this);

static Vector* equalActivate(Vector *this);

static Vector* reluActivate(Vector *this);

static Vector* sigmoidDerivative(Vector *this);

static Vector* softmaxDerivative(Vector *this);

static Vector* reluDerivative(Vector *this);

static Vector* equalDerivative(Vector *this);

static Activator sigmoidActivator;

static Activator softmaxActivator;

static Activator equalActivator;

static Activator reluActivator;

void initActivatorMap() {
    sigmoidActivator.activate = sigmoidActivate;
    sigmoidActivator.derivative = sigmoidDerivative;

    softmaxActivator.activate = softmaxActivate;
    softmaxActivator.derivative = softmaxDerivative;

    equalActivator.activate = equalActivate;
    equalActivator.derivative = equalDerivative;

    reluActivator.activate = reluActivate;
    reluActivator.derivative = reluDerivative;
}

Activator* getActivator(ActivatorKind kind) {
    if (kind == SIGMOID) {
        return &sigmoidActivator;
    } else if (kind == SOFTMAX) {
        return &softmaxActivator;
    } else if (kind == EQUAL) {
        return &equalActivator;
    } else if (kind == RELU) {
        return &reluActivator;
    }
    return NULL;
}

static Vector* sigmoidActivate(Vector *this) {

    assertNotNull(this, "vector instance is null for sigmoid activate operation!");

    int thisCount = this->getElementCount(this);
    Vector *resultVector = createVector(thisCount);
    resultVector->copyVector(resultVector, this);

    int vectorCount = resultVector->getElementCount(resultVector);;
    for (int i=0;i<vectorCount;++i) {
        float value = resultVector->getValue(resultVector, i);
        value = 1.0/(1.0 + exp(-value));
        resultVector->setValue(resultVector, i, value);
    }
    return resultVector;
}

static Vector* softmaxActivate(Vector *this) {

    assertNotNull(this, "vector instance is null for softmax activate operation!");

    int thisCount = this->getElementCount(this);
    Vector *resultVector = createVector(thisCount);
    resultVector->copyVector(resultVector, this);

    int vectorCount = resultVector->getElementCount(resultVector);
    float maxElement = resultVector->getValue(resultVector, 0);
    for (int i=0;i<vectorCount;++i) {
        if (resultVector->getValue(resultVector, i) > maxElement) {
            maxElement = resultVector->getValue(resultVector, i);
        }
    }

    float sum = 0.0;
    for (int i=0;i<vectorCount;++i) {
        float value = resultVector->getValue(resultVector, i);
        sum += exp(value - maxElement);
    }

    for (int i=0;i<vectorCount;++i) {
        float value = resultVector->getValue(resultVector, i);
        float item = exp(value - maxElement)/sum;
       resultVector->setValue(resultVector, i, item);
    }
    return resultVector;
}

static Vector* equalActivate(Vector *this) {

    assertNotNull(this, "vector instance is null for equal activate operation!");

    int thisCount = this->getElementCount(this);
    Vector *resultVector = createVector(thisCount);

    resultVector->copyVector(resultVector, this);
    return resultVector;
}

static Vector* reluActivate(Vector *this) {
    
    assertNotNull(this, "vector instance is null for relu activate operation!");

    int thisCount = this->getElementCount(this);
    Vector *resultVector = createVector(thisCount);
    for (int i=0;i<thisCount;++i) {
        float thisValue = this->getValue(this, i);
        if (thisValue > 0.0) {
            resultVector->setValue(resultVector, i, thisValue);
        } else {
            thisValue = thisValue * RELU_FACTOR;
            resultVector->setValue(resultVector, i, thisValue);
        }
    }
    return resultVector;
}

static Vector* sigmoidDerivative(Vector *this) {

    assertNotNull(this, "vector instance is null for sigmoid derivative operation!");

    int thisCount = this->getElementCount(this);
    Vector *resultVector = createVector(thisCount);
    resultVector->copyVector(resultVector, this);

    int vectorCount = resultVector->getElementCount(resultVector);
    for (int i=0;i<vectorCount;++i) {
        float value = resultVector->getValue(resultVector, i);
        float result = value * (1.0 - value);
        resultVector->setValue(resultVector, i, result);
    }
    return resultVector;
}

static Vector* softmaxDerivative(Vector *this) {
    return NULL;
}

static Vector* equalDerivative(Vector *this) {

    assertNotNull(this, "vector instance is null for equal derivative operation!");

    int thisCount = this->getElementCount(this);
    Vector *resultVector = createVector(thisCount);

    int vectorCount = resultVector->getElementCount(resultVector);
    for (int i=0;i<vectorCount;++i) {
        resultVector->setValue(resultVector, i, 1.0);
    }
    return resultVector;
}

static Vector* reluDerivative(Vector *this) {
    assertNotNull(this, "vector instance is null for relu derivative operation!");

    int thisCount = this->getElementCount(this);
    Vector *resultVector = createVector(thisCount);
    resultVector->copyVector(resultVector, this);

    int vectorCount = resultVector->getElementCount(resultVector);
    for (int i=0;i<vectorCount;++i) {
        if (resultVector->getValue(resultVector, i) >= 0.0) {
            resultVector->setValue(resultVector, i, 1.0);
        } else {
            resultVector->setValue(resultVector, i, RELU_FACTOR);
        }
    }
    return resultVector;
}