typedef struct Map Map;

typedef struct Word Word;

typedef struct Pair Pair;

typedef struct Symbol Symbol;

typedef struct Occurance Occurance;

typedef struct PairState PairState;

typedef struct Vocabulary Vocabulary;

#define MAX_SYMBOL_LENGTH   128

struct Symbol {

    int id;

    short length;

    char text[MAX_SYMBOL_LENGTH];
};

struct Pair {

    int leftSymbolId;

    int rightSymbolId;

    int newSymbolId;
};

struct Occurance {

    Word *word;

    int position;
};

struct PairState {

    Pair *pair;

    List *occuranceList;

    int frequency;

    int queueIndex;

    void (*addWordOccurance)(PairState *this, Word *word, int position);
};

struct Word {

    int *symbolIds;

    int symbolCount;

    int frequency;

    String *token;
};

struct Vocabulary {

    void (*addWordToken)(Vocabulary *this, Word *word);

    Word* (*createWordToken)(Vocabulary *this, String *token);

    bool (*containWordToken)(Vocabulary *this, String *token);

    Word* (*getWordByToken)(Vocabulary *this, String *token);

    bool (*trainFinished)(Vocabulary *this);

    void (*startProcessTrain)(Vocabulary *this);

    void (*saveVocabulary)(Vocabulary *this, char *filepath);

    void (*loadVocabulary)(Vocabulary *this, char *filepath);

    void (*saveMergeRule)(Vocabulary *this, char *filepath);

    void (*loadMergeRule)(Vocabulary *this, char *filepath);

    List* (*encodeTokenize)(Vocabulary *this, String *text);

    String* (*decodeTokenize)(Vocabulary *this, List *tokenIdList);

    void (*printWordStatData)(Vocabulary *this);
};

Vocabulary* createVocabulary(int maxSymbolCount);

int PairHashCode(Object *object);

bool PairEqualFunc(Object *pair1, Object *pair2);

bool WordEqualFunc(Object *word1, Object *word2);

bool OccuranceEqualFunc(Object *occurance1, Object *occurance2);

bool PairStateEqualFunc(Object *pair1, Object *pair2);

int PairStateCompareFunc(Object *pairState1, Object *pairState2);