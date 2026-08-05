#include <stdlib.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"

#include "mergerule.h"

MergeRule* createMergeRule(int rank, int leftSymbolId, int rightSymbolId) {
    MergeRule *mergeRule = (MergeRule*)allocate(sizeof(MergeRule));
    mergeRule->rank = rank;
    mergeRule->leftSymbolId = leftSymbolId;
    mergeRule->rightSymbolId = rightSymbolId;

    return mergeRule;
}

bool MergeRuleEqualFunc(Object *obj1, Object *obj2) {
    MergeRule *rule1 = (MergeRule*)obj1;
    MergeRule *rule2 = (MergeRule*)obj2;

    if (rule1 == rule2) {
        return true;
    }

    if (rule1 != NULL && rule2 != NULL) {
        return (rule1->leftSymbolId == rule2->leftSymbolId && 
                rule1->rightSymbolId == rule2->rightSymbolId);
    }

    return false;
}