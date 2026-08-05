#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"
#include "../datatype/datatype.h"
#include "../datatype/integertype.h"
#include "../datatype/stringtype.h"
#include "../datastruct/arraylist.h"

#include "tokenutils.h"
#include "vocabulary.h"
#include "tokenizer.h"

#define MAX_VOCABULARY_COUNT            10000
#define MAX_SEPARATE_WORD_LENGTH        1024
#define INITIAL_WORD_COUNT_PER_INPUT    64
#define INITIAL_TOKEN_COUNT_PER_INPUT   128

typedef struct TokenizerImpl TokenizerImpl;

struct TokenizerImpl {

    Tokenizer base;

    Vocabulary *vocabulary;

    List *wordList;
};

static Tokenizer *tokenizer;

static Vocabulary* getVocabulary(Tokenizer *this);

static List* encodeToken(Tokenizer *this, char *inputText);

static char* decodeToken(Tokenizer *this, List *tokenList);

static List* preTokenize(Tokenizer *this, char *inputText);

static char wordBuffer[MAX_SEPARATE_WORD_LENGTH];

void initTokenizerFacility() {
    if (tokenizer == NULL) {
        TokenizerImpl *tokenizerImpl = (TokenizerImpl*)allocate(sizeof(TokenizerImpl));
        tokenizerImpl->base.getVocabulary = getVocabulary;
        tokenizerImpl->base.encodeToken = encodeToken;
        tokenizerImpl->base.decodeToken = decodeToken;

        tokenizerImpl->vocabulary = createVocabulary(MAX_VOCABULARY_COUNT);
        tokenizer = (Tokenizer*)tokenizerImpl;
    }
}

Tokenizer *getTokenizer() {
    return tokenizer;
}

static List* encodeToken(Tokenizer *this, char *inputText) {
    TokenizerImpl *impl = (TokenizerImpl*)this;
    Vocabulary *vocabulary = impl->vocabulary;
    
    List *wordList = preTokenize(this, inputText);
    List *resultTokenList = createArrayList(IntegerEqualFun, INITIAL_TOKEN_COUNT_PER_INPUT);

    int wordCount = wordList->getSize(wordList);
    for (int i=0;i<wordCount;++i) {
        String *word = wordList->get(wordList, i);
        List* tokenList = vocabulary->encodeTokenize(vocabulary, word);
        resultTokenList->addAll(resultTokenList, tokenList);
        releaseArrayList(tokenList);
        releaseString(word);
    }

    releaseArrayList(wordList);

    return resultTokenList;
}

static char* decodeToken(Tokenizer *this, List *tokenList) {
    TokenizerImpl *impl = (TokenizerImpl*)this;
    Vocabulary *vocabulary = impl->vocabulary;

    String *result = vocabulary->decodeTokenize(vocabulary, tokenList);
    return result->getValue(result);
}

static List* preTokenize(Tokenizer *this, char *inputText) {
    List *wordList = createArrayList(StringEqualFun, INITIAL_WORD_COUNT_PER_INPUT);

    ParseState state = NONE;
    int i = 0, index = 0;
    int limit = strlen(inputText);
    while (i<limit) {
        char character = inputText[i];
        if (isCharacter(character)) { 
            state = WORD;
            wordBuffer[index] = character;
            index++;
        } else if (isSpace(character)) {
            if (state == WORD) {
                String *word = createStringWithRange(wordBuffer, 0, index);
                wordList->add(wordList, word);
                index = 0;
            }
            state = SPACE_PREFIX;
            wordBuffer[index] = character;
            index++;
        } else if (isPunctuation(character)) {
            if (state == WORD || state == SPACE_PREFIX) {
                String *word = createStringWithRange(wordBuffer, 0, index);
                wordList->add(wordList, word);
                index = 0;
            }
            state = PUNCTUATION;
            wordBuffer[0] = character;
            String *word = createStringWithRange(wordBuffer, 0, 1);
            wordList->add(wordList, word);
            index = 0;
        }

        if (i==limit-1 && index>0) {
            String *word = createStringWithRange(wordBuffer, 0, index);
            wordList->add(wordList, word);
            index = 0;
        }
        i++;
    }
    return wordList;
}

static Vocabulary* getVocabulary(Tokenizer *this) {
    TokenizerImpl *thisImpl = (TokenizerImpl*)this;
    return thisImpl->vocabulary;
}