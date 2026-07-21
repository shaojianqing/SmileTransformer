#include <stdlib.h>
#include <math.h>

#include "../common/common.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"
#include "../generator/generator.h"

#include "bias.h"
#include "vector.h"
#include "activator.h"
#include "loss.h"

const float eps = 1e-7f;

static float equalMseLossFunc(Vector *predict, Vector *target);

static float softmaxCelLossFunc(Vector *predict, Vector *target);

static Vector* equalMseGradientFunc(Vector *predict, Vector *target);

static Vector* softmaxCelGradientFunc(Vector *predict, Vector *target);

ActivatorLossFunc getActivatorLossFunc(ActivatorLossKind kind) {
    if (kind == EQUAL_MSE) {
        return equalMseLossFunc;
    } else if (kind == SOFTMAX_CEL) {
        return softmaxCelLossFunc;
    }
    return NULL;
}

ActivatorGradientFunc getActivatorGradientFunc(ActivatorLossKind kind) {
    if (kind == EQUAL_MSE) {
        return equalMseGradientFunc;
    } else if (kind == SOFTMAX_CEL) {
        return softmaxCelGradientFunc;
    }
    return NULL;
}

Activator* getActivatorByActivatorLossKind(ActivatorLossKind kind) {
    if (kind == EQUAL_MSE) {
        return getActivator(EQUAL);
    } else if (kind == SOFTMAX_CEL) {
        return getActivator(SOFTMAX);
    }
    return NULL;
}

static float equalMseLossFunc(Vector *predict, Vector *target) {

    assertNotNull(predict, "predict vector instance is null for equal mse loss calculation!");
    assertNotNull(target, "target vector instance is null for equal mse loss calculation!");

    assertDataMatch(predict->getElementCount(predict), target->getElementCount(target), "predict and target vector does not match for mse loss calculation!");
    
    float sum = 0.0;
    int predictCount = predict->getElementCount(predict);
    for (int i=0;i<predictCount;++i) {
        float difference = predict->getValue(predict, i) - target->getValue(target, i);
        sum += difference*difference;
    }
    sum /= (predictCount*2);
    return sum;
}

static float softmaxCelLossFunc(Vector *predict, Vector *target) {

    assertNotNull(predict, "predict vector instance is null for softmax cel loss calculation!");
    assertNotNull(target, "target vector instance is null for softmax cel loss calculation!");

    assertDataMatch(predict->getElementCount(predict), target->getElementCount(target), "predict and target vector does not match for softmax cel loss calculation!");

    float sum = 0.0;
    int predictCount = predict->getElementCount(predict);
    for (int i=0;i<predictCount;++i) {
        float predictValue = predict->getValue(predict, i);
        float targetValue = target->getValue(target, i);
        predictValue = fmaxf(predictValue, eps);
        sum -= log(predictValue)*targetValue;
    }
    return sum;
}

static Vector* equalMseGradientFunc(Vector *predict, Vector *target) {

    assertNotNull(predict, "predict vector instance is null for equal mse gradient calculation!");
    assertNotNull(target, "target vector instance is null for equal mse gradient calculation!");

    assertDataMatch(predict->getElementCount(predict), target->getElementCount(target), "predict and target vector does not match for equal mse gradient calculation!");

    int predictCount = predict->getElementCount(predict);
    Vector *gradient = createVector(predictCount);
    for (int i=0;i<predictCount;++i) {
        float predictValue = predict->getValue(predict, i);
        float targetValue = target->getValue(target, i);
        float gradientValue = predictValue - targetValue;
        gradient->setValue(gradient, i, gradientValue);
    }
    return gradient;
}

static Vector* softmaxCelGradientFunc(Vector *predict, Vector *target) {

    assertNotNull(predict, "predict vector instance is null for softmax cel gradient calculation!");
    assertNotNull(target, "target vector instance is null for softmax cel gradient calculation!");

    assertDataMatch(predict->getElementCount(predict), target->getElementCount(target), "predict and target vector does not match for softmax cel gradient calculation!");

    int predictCount = predict->getElementCount(predict);
    Vector *gradient = createVector(predictCount);
    for (int i=0;i<predictCount;++i) {
        float predictValue = predict->getValue(predict, i);
        float targetValue = target->getValue(target, i);
        float gradientValue = predictValue - targetValue;
        gradient->setValue(gradient, i, gradientValue);
    }
    return gradient;
}
