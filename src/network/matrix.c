#include <stdlib.h>

#include "../common/common.h"
#include "../memory/memory.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"
#include "../generator/generator.h"

#include "bias.h"
#include "vector.h"
#include "matrix.h"

typedef struct MatrixImpl {

    Matrix base;

    float* data;

    int rowCount;

    int columnCount;

} MatrixImpl;

static Exception MemoryAllocException = {MemoryAllocExceptionType};

static int getRowCount(Matrix *this);

static int getColumnCount(Matrix *this);

static void addMatrix(Matrix *this, Matrix *matrix);

static void subMatrix(Matrix *this, Matrix *matrix);

static Vector* mulVector(Matrix *this, Vector *vector);

static Matrix* mulMatrix(Matrix *this, Matrix *matrix);

static void mulNumber(Matrix *this, float number);

static float getValue(Matrix *this, int row, int column);

static void setValue(Matrix *this, int row, int column, float value);

static int calculateIndex(MatrixImpl *this, int row, int column);

Matrix* createMatrix(int rowCount, int columnCount, Generator generator) {
    MatrixImpl *impl = (MatrixImpl*)allocate(sizeof(MatrixImpl));
    if (impl != NULL) {
        impl->base.addMatrix = addMatrix;
        impl->base.subMatrix = subMatrix;
        impl->base.getRowCount = getRowCount;
        impl->base.getColumnCount = getColumnCount;
        impl->base.mulVector = mulVector;
        impl->base.mulMatrix = mulMatrix;
        impl->base.mulNumber = mulNumber;
        impl->base.getValue = getValue;
        impl->base.setValue = setValue;

        impl->rowCount = rowCount;
        impl->columnCount = columnCount;
        impl->data = (float *)allocate(sizeof(float)*rowCount*columnCount);
        
        if (generator != NULL) {
            int totalCount = rowCount*columnCount;
            for (int i=0;i<totalCount;++i) {
                impl->data[i] = generator();
            }
        }
    } else {
        throw(&MemoryAllocException, "can not allocate memory for matrix creation.");
    }
    return (Matrix*)impl;
}

void releaseMatrix(Matrix *matrix) {
    if (matrix != NULL) {
        MatrixImpl *impl = (MatrixImpl*)matrix;
        release(impl->data);
        release(impl);
    }
}

static int getRowCount(Matrix *this) {
    if (this != NULL) {
        MatrixImpl *thisImpl = (MatrixImpl*)this;
        return thisImpl->rowCount;
    }
    return 0;
}

static int getColumnCount(Matrix *this) {
    if (this != NULL) {
        MatrixImpl *thisImpl = (MatrixImpl*)this;
        return thisImpl->columnCount;
    }
    return 0;
}

static Vector* mulVector(Matrix *this, Vector *vector) {

    assertNotNull(this, "matrix instance is null for matrix and vector multiplication operation!");
    assertNotNull(vector, "vector instance is null for matrix and vector multiplication operation!");

    assertDataMatch(this->getColumnCount(this), vector->getElementCount(vector), "matrix column count does not match vector element count for matrix and vector multiplication operation!");

    Vector *resultVector = createVector(this->getRowCount(this));
    for (int i=0;i<this->getRowCount(this);++i) {
        float sum = 0.0;
        for (int j=0;j<this->getColumnCount(this);++j) {
            float matrixValue = this->getValue(this, i, j);
            float vectorValue = vector->getValue(vector, j);
            sum += matrixValue * vectorValue;
            resultVector->setValue(resultVector, i, sum);
        }
    }
    return resultVector;
}

static void addMatrix(Matrix *this, Matrix *matrix) {
    
    assertNotNull(this, "matrix instance is null for matrix addition operation!");
    assertNotNull(matrix, "matrix instance is null for matrix addition operation!");

    assertDataMatch(this->getRowCount(this), matrix->getRowCount(matrix), "matrix row count does not match for matrix addition operation!");
    assertDataMatch(this->getColumnCount(this), matrix->getColumnCount(matrix), "matrix column count does not match for matrix addition operation!");

    for (int i=0;i<this->getRowCount(this);++i) {
        for (int j=0;j<this->getColumnCount(this);++j) {
            float matrixValue = matrix->getValue(matrix, i, j);
            float thisValue = this->getValue(this, i, j);

            thisValue += matrixValue;
            this->setValue(this, i, j, thisValue);
        }
    }
}

static void subMatrix(Matrix *this, Matrix *matrix) {
    
    assertNotNull(this, "matrix instance is null for matrix subtraction operation!");
    assertNotNull(matrix, "matrix instance is null for matrix subtraction operation!");

    assertDataMatch(this->getRowCount(this), matrix->getRowCount(matrix), "matrix row count does not match for matrix subtraction operation!");
    assertDataMatch(this->getColumnCount(this), matrix->getColumnCount(matrix), "matrix column count does not match for matrix subtraction operation!");

    for (int i=0;i<this->getRowCount(this);++i) {
        for (int j=0;j<this->getColumnCount(this);++j) {
            float matrixValue = matrix->getValue(matrix, i, j);
            float thisValue = this->getValue(this, i, j);

            thisValue -= matrixValue;
            this->setValue(this, i, j, thisValue);
        }
    }
}

static Matrix* mulMatrix(Matrix *this, Matrix *matrix) {
    
    assertNotNull(this, "matrix instance is null for matrix multiplication operation!");
    assertNotNull(matrix, "matrix instance is null for matrix multiplication operation!");

    assertDataMatch(this->getColumnCount(this), matrix->getRowCount(matrix), "this column count does not match matrix row count for matrix multiplication operation!");

    Matrix *resultMatrix = createMatrix(this->getRowCount(this), matrix->getColumnCount(matrix), NULL);
    for (int k=0;k<matrix->getColumnCount(matrix);++k) {
        for (int i=0;i<this->getRowCount(this);++i) {
            float sum = 0.0;
            for (int j=0;j<this->getColumnCount(this);++j) {
                float thisValue = this->getValue(this, i, j);
                float matrixValue = matrix->getValue(matrix, j, k);
                sum += thisValue * matrixValue;
                resultMatrix->setValue(resultMatrix, i, k, sum);
            }
        }
    }
    return resultMatrix;
}

static void mulNumber(Matrix *this, float number) {

    assertNotNull(this, "matrix instance is null for matrix number multiplication operation!");

    for (int i=0;i<this->getRowCount(this);++i) {
        for (int j=0;j<this->getColumnCount(this);++j) {
            float value = this->getValue(this, i, j);
            this->setValue(this, i, j, value * number);
        }
    }
}

static float getValue(Matrix *this, int row, int column) {
    MatrixImpl *thisImpl = (MatrixImpl*)this;
    int index = calculateIndex(thisImpl, row, column);
    return thisImpl->data[index];
}

static void setValue(Matrix *this, int row, int column, float value) {
    MatrixImpl *thisImpl = (MatrixImpl*)this;
    int index = calculateIndex(thisImpl, row, column);
    thisImpl->data[index] = value;
}

static int calculateIndex(MatrixImpl *this, int row, int column) {
    int columnCount = this->columnCount;
    return row*columnCount + column;
}