#include <stdlib.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"

#include "integertype.h"

typedef struct IntegerImpl IntegerImpl;

struct IntegerImpl {

    Integer base;

    int value;
};

static int getValue(Integer *this);

static void setValue(Integer *this, int value);

static Exception MemoryAllocException = {MemoryAllocExceptionType};

Integer* createInteger(int value) {
    IntegerImpl *impl = (IntegerImpl*)allocate(sizeof(IntegerImpl));
    if (impl != NULL) {
        impl->base.getValue = getValue;
        impl->base.setValue = setValue;

        impl->value = value;
    } else {
        throw(&MemoryAllocException, "can not allocate memory for integer creation.");
    }
    return (Integer*)impl;
}

static int getValue(Integer *this) {
    IntegerImpl *thisImpl = (IntegerImpl*)this;
    return thisImpl->value;
}

static void setValue(Integer *this, int value) {
    IntegerImpl *thisImpl = (IntegerImpl*)this;
    thisImpl->value = value;
}

int IntegerHashCode(Object *object) {
    if (object != NULL) {
        Integer *integer = (Integer*)object;
        return integer->getValue(integer);
    }
    return 0;
}

bool IntegerEqualFun(Object *object1, Object *object2) {
    Integer *integer1 = (Integer*)object1;
    Integer *integer2 = (Integer*)object2;
    if (integer1 != NULL && integer2 != NULL) {
        if (integer1->getValue(integer1) == integer2->getValue(integer2)) {
            return true;
        } else {
            return false;
        }
    }
    
    if (integer1 == NULL && integer2 == NULL) {
        return true;
    }

    return false;
}

int IntegerCompareFun(Object *object1, Object *object2) {
    Integer *integer1 = (Integer*)object1;
    Integer *integer2 = (Integer*)object2;
    if (integer1 != NULL && integer2 != NULL) {
        if (integer1->getValue(integer1) > integer2->getValue(integer2)) {
            return 1;
        } else if (integer1->getValue(integer1) < integer2->getValue(integer2)) {
            return -1;
        } else {
            return 0;
        }
    }
    return 0;
}