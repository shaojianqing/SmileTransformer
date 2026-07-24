typedef struct Map Map;

typedef struct Word Word;

typedef struct Symbol Symbol;

typedef struct Vocabulary Vocabulary;

#define MAX_SYMBOL_LENGTH   64

struct Symbol {

    int id;

    short length;

    char text[MAX_SYMBOL_LENGTH];
};

struct Word {

    int *symbolIds;

    int symbolCount;

    int frequency;

    String *token;
};

struct Vocabulary {

    int idSequence;

    Symbol *symbols;

    int symbolCount;

    Map *textSymbolMap;

    int (*buildCharacterSymbol)(Vocabulary *this, char character);
};

Vocabulary* createVocabulary(int maxSymbolCount);

Word* createWord(String *token, Vocabulary *vocabulary); 