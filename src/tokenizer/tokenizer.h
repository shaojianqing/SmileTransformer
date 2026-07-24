typedef struct Tokenizer Tokenizer;

struct Tokenizer {

    Vocabulary* (*getVocabulary)(Tokenizer *this);

    Word* (*buildWord)(Tokenizer *this, String *token);
};

void initTokenizerFacility();

Tokenizer *getTokenizer();