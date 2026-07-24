#include <stdlib.h>
#include <stdio.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"
#include "../datatype/datatype.h"
#include "../datatype/stringtype.h"
#include "../memory/memory.h"

#include "vocabulary.h"
#include "tokenizer.h"

#define MAX_VOCABULARY_COUNT    8000

typedef struct TokenizerImpl TokenizerImpl;

struct TokenizerImpl {

    Tokenizer base;

    Vocabulary *vocabulary;
};

static Tokenizer *tokenizer;

static Vocabulary* getVocabulary(Tokenizer *this);

static Word* buildWord(Tokenizer *this, String *token);

static Exception MemoryAllocException = {MemoryAllocExceptionType};

void initTokenizerFacility() {
    if (tokenizer == NULL) {
       TokenizerImpl *tokenizerImpl = (TokenizerImpl*)allocate(sizeof(TokenizerImpl));
       if (tokenizerImpl != NULL) {
           tokenizerImpl->base.buildWord = buildWord;
           tokenizerImpl->base.getVocabulary = getVocabulary;

           tokenizerImpl->vocabulary = createVocabulary(MAX_VOCABULARY_COUNT);
           tokenizer = (Tokenizer*)tokenizerImpl;
       } else {
            throw(&MemoryAllocException, "can not allocate memory for tokenizer creation.");
       }
    }
}

Tokenizer *getTokenizer() {
    return tokenizer;
}

static Vocabulary* getVocabulary(Tokenizer *this) {
    TokenizerImpl *thisImpl = (TokenizerImpl*)this;
    return thisImpl->vocabulary;
}

static Word* buildWord(Tokenizer *this, String *token) {
    TokenizerImpl *thisImpl = (TokenizerImpl*)this;
    Vocabulary *vocabulary = thisImpl->vocabulary;
    return createWord(token, vocabulary);
}