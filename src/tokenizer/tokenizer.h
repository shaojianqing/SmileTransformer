typedef struct Tokenizer Tokenizer;

typedef struct TokenList TokenList;

struct Tokenizer {

    Vocabulary* (*getVocabulary)(Tokenizer *this);

    List* (*encodeToken)(Tokenizer *this, char *inputText);

    char* (*decodeToken)(Tokenizer *this, List *tokenList);
};

void initTokenizerFacility();

Tokenizer *getTokenizer();