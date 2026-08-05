typedef struct MergeRule MergeRule;

struct MergeRule {

    int rank;

    int leftSymbolId;

    int rightSymbolId;

    int newSymbolId;
};

MergeRule* createMergeRule(int rank, int leftSymbolId, int rightSymbolId);

bool MergeRuleEqualFunc(Object *rule1, Object *rule2);