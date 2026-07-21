#include <stdio.h>
#include <stdlib.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"
#include "../generator/generator.h"

#include "bias.h"
#include "vector.h"
#include "matrix.h"

typedef struct VectorImpl {

    Vector base;

    float *elements;

    int count;

} VectorImpl;

static int getElementCount(Vector *this);

static float mulScalar(Vector *this, Vector *target);

static Matrix* mulTensor(Vector *this, Vector *target);

static Vector* mulHadamard(Vector *this, Vector *target);

static Vector* mulMatrixVector(Vector *this, Matrix *matrix);

static void addVector(Vector *this, Vector *target);

static void addBias(Vector *this, Bias *bias);

static void copyVector(Vector *this, Vector *target);

static float getValue(Vector *this, int index);

static void setValue(Vector *this, int index, float value);

static Exception MemoryAllocException = {MemoryAllocExceptionType};

Vector* createVector(int count) {
    VectorImpl *impl = (VectorImpl*)allocate(sizeof(VectorImpl));
    if (impl != NULL) {
        impl->base.addBias = addBias;
        impl->base.addVector = addVector;
        impl->base.copyVector = copyVector;
        impl->base.mulScalar = mulScalar;
        impl->base.mulTensor = mulTensor;
        impl->base.mulHadamard = mulHadamard;
        impl->base.mulMatrixVector = mulMatrixVector;
        impl->base.getElementCount = getElementCount;
        impl->base.getValue = getValue;
        impl->base.setValue = setValue;

        impl->elements = (float *)allocate(sizeof(float)*count);
        impl->count = count;
    } else {
        throw(&MemoryAllocException, "can not allocate memory for vector creation.");
    }
    return (Vector*)impl;
}

void releaseVector(Vector *this) {
    if (this != NULL) {
        VectorImpl *impl = (VectorImpl*)this;
        release(impl->elements);
        release(impl);
    }
}

static int getElementCount(Vector *this) {
    if (this != NULL) {
        VectorImpl *impl = (VectorImpl*)this;
        return impl->count;
    }
    return 0;
}

static float mulScalar(Vector *this, Vector *target) {

    assertNotNull(this, "vector instance is null for multiplication scalar operation!");
    assertNotNull(target, "vector instance is null for multiplication scalar operation!");

    VectorImpl *thisImpl = (VectorImpl*)this;
    VectorImpl *targetImpl = (VectorImpl*)target;

    assertDataMatch(thisImpl->count, targetImpl->count, "vector count does not match for multiplication scalar operation!");

    float sum = 0.0;
    for (int i=0;i<thisImpl->count;++i) {
        float thisValue = thisImpl->elements[i];
        float targetValue = targetImpl->elements[i];
        sum += thisValue * targetValue;
    }
    return sum;
}

static Matrix* mulTensor(Vector *this, Vector *target) {

    assertNotNull(this, "vector instance is null for tensor multiplication operation!");
    assertNotNull(target, "vector instance is null for tensor multiplication operation!");

    VectorImpl *thisImpl = (VectorImpl*)this;
    VectorImpl *targetImpl = (VectorImpl*)target;

    Matrix *resultMatrix = createMatrix(thisImpl->count, targetImpl->count, NULL);
    for (int i=0;i<thisImpl->count;++i) {
        for (int j=0;j<targetImpl->count;++j) {
            float thisValue = thisImpl->elements[i];
            float targetValue = targetImpl->elements[j];
            float resultValue = thisValue * targetValue;
            resultMatrix->setValue(resultMatrix, i, j, resultValue);
        }
    }
    return resultMatrix;
}

static Vector* mulHadamard(Vector *this, Vector *target) {

    assertNotNull(this, "vector instance is null for hadamard multiplication operation!");
    assertNotNull(target, "vector instance is null for hadamard multiplication operation!");

    VectorImpl *thisImpl = (VectorImpl*)this;
    VectorImpl *targetImpl = (VectorImpl*)target;

    assertDataMatch(thisImpl->count, targetImpl->count, "vector count does not match for multiplication hadamard operation!");

    Vector *resultVector = createVector(thisImpl->count);
    for (int i=0;i<thisImpl->count;++i) {
        float thisValue = thisImpl->elements[i];
        float targetValue = targetImpl->elements[i];
        resultVector->setValue(resultVector, i, thisValue * targetValue);
    }
    return resultVector;
}

static Vector* mulMatrixVector(Vector *this, Matrix *matrix) {

    assertNotNull(this, "vector instance is null for multiplication between vector and matrix operation!");
    assertNotNull(matrix, "matrix instance is null for multiplication between vector and matrix operation!");

    VectorImpl *thisImpl = (VectorImpl*)this;

    assertDataMatch(thisImpl->count, matrix->getRowCount(matrix), "vector and matrix does not match for multiplication between vector and matrix operation!");

    int vectorCount = matrix->getColumnCount(matrix);
    Vector *resultVector = (Vector*)createVector(vectorCount);
    for (int i=0;i<vectorCount;++i) {
        float resultValue = 0.0;
        for (int j=0;j<thisImpl->count;++j) {
            float vectorValue = this->getValue(this, j);
            float matrixValue = matrix->getValue(matrix, j, i);
            resultValue += vectorValue * matrixValue;
        }
        resultVector->setValue(resultVector, i, resultValue);
    }
    return resultVector;
}

static void addVector(Vector *this, Vector *target) {

    assertNotNull(this, "vector instance is null for vector addition operation!");
    assertNotNull(target, "vector instance is null for vector addition operation!");

    VectorImpl *thisImpl = (VectorImpl*)this;
    VectorImpl *targetImpl = (VectorImpl*)target;

    assertDataMatch(thisImpl->count, targetImpl->count, "vector count does not match for vector addition operation!");

    for (int i=0;i<this->getElementCount(this);++i) {
        float thisValue = thisImpl->elements[i];
        float targetValue = targetImpl->elements[i];

        thisImpl->elements[i] = thisValue + targetValue;
    }
}

static void addBias(Vector *this, Bias *bias) {

    assertNotNull(this, "vector instance is null for vector addition operation!");
    assertNotNull(bias, "bias instance is null for vector addition operation!");

    VectorImpl *thisImpl = (VectorImpl*)this;

    assertDataMatch(this->getElementCount(this), bias->getElementCount(bias), "vector count does not match for vector and bias addition operation!");

    for (int i=0;i<this->getElementCount(this);++i) {
        float thisValue = this->getValue(this, i);
        float biasValue = bias->getValue(bias, i);

        float totalValue = thisValue + biasValue;
        this->setValue(this, i, totalValue);
    }
}

static void copyVector(Vector *this, Vector *target) {

    assertNotNull(this, "vector instance is null for vector copy operation!");
    assertNotNull(target, "vector instance is null for vector copy operation!");

    VectorImpl *thisImpl = (VectorImpl*)this;
    VectorImpl *targetImpl = (VectorImpl*)target;

    assertDataMatch(thisImpl->count, targetImpl->count, "vector count does not match for vector copy operation!");

    for (int i=0;i<thisImpl->count;++i) {
        thisImpl->elements[i] = targetImpl->elements[i];
    }
}

static float getValue(Vector *this, int index) {
    if (index < this->getElementCount(this)) {
        VectorImpl *thisImpl = (VectorImpl*)this;
        return thisImpl->elements[index];
    }
    return 0.0;
}

static void setValue(Vector *this, int index, float value) {
    if (index < this->getElementCount(this)) {
        VectorImpl *thisImpl = (VectorImpl*)this;
        thisImpl->elements[index] = value;
    }
}
