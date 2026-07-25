#include <stdlib.h>
#include <stdio.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"
#include "../datatype/datatype.h"
#include "../datatype/stringtype.h"
#include "../datastruct/arraylist.h"
#include "../datastruct/hashmap.h"

#include "vocabulary.h"
#include "tokenizer.h"
#include "bpetrainer.h"

#define MAX_WORD_LENGTH       64
#define WORD_MAXIMUM_COUNT    5000

typedef struct BPETrainerImpl BPETrainerImpl;

struct BPETrainerImpl {

    BPETrainer base;

    Map *wordDataMap;

    List *wordDataList;

    Tokenizer *tokenizer;
};

static bool isCharacter(char character);

static bool isPunctuation(char character);

static void buildWord(BPETrainer *this, char *buffer, int length);

static void preTrainLine(BPETrainer *this, char *lineBuffer, int limit);

static void printWordStat(BPETrainer *this);

static Exception MemoryAllocException = {MemoryAllocExceptionType};

BPETrainer *constructBPETrainer() {
    BPETrainerImpl *impl = (BPETrainerImpl *)allocate(sizeof(BPETrainerImpl));
    if (impl != NULL) {
        impl->base.preTrainLine = preTrainLine;
        impl->base.printWordStat = printWordStat;

        impl->tokenizer = getTokenizer();
        impl->wordDataMap = createHashMap(StringHashCode, StringEqualFun, WORD_MAXIMUM_COUNT);
        impl->wordDataList = createArrayList(StringEqualFun, WORD_MAXIMUM_COUNT);
    } else {
        throw(&MemoryAllocException, "can not allocate memory for bpe trainer creation.");
    }
    return (BPETrainer*)impl;
}

static void preTrainLine(BPETrainer *this, char *lineBuffer, int limit) {

    int index = 0;
    char buffer[MAX_WORD_LENGTH];
    for (int i=0;i<limit;++i) {
        char character = lineBuffer[i];
        if (isCharacter(character)) {
            buffer[index] = character;
            index++;
        } else {
            if (index > 0) {
                buildWord(this, buffer, index);
                index = 0;
            }

            if (isPunctuation(character)) {
                buffer[0] = character;
                buildWord(this, buffer, 1);
            }
        }
    }
}

static void printWordStat(BPETrainer *this) {
    BPETrainerImpl *thisImpl = (BPETrainerImpl*)this;
    Map *wordDataMap = thisImpl->wordDataMap;
    List *wordDataList = thisImpl->wordDataList;
    int totalTokenCount = wordDataList->getSize(wordDataList);
    for (int i=0;i<totalTokenCount;++i) {
        String *token = wordDataList->get(wordDataList, i);
        Word *word = wordDataMap->get(wordDataMap, token);

        //printf("%s ====> [%d]\n", token->getValue(token), word->frequency);
    }

    printf("total word count ====> [%d]\n\n", totalTokenCount);

    Tokenizer *tokenizer = thisImpl->tokenizer;
    Vocabulary *vocabulary = tokenizer->getVocabulary(tokenizer);
    int totalSymbolCount = vocabulary->idSequence;
    for (int i=0;i<totalSymbolCount;++i) {
        Symbol symbol = vocabulary->symbols[i];
        printf("[symbol id:%d] ====> [%s]\n", symbol.id, symbol.text);
    }
}

static void buildWord(BPETrainer *this, char *buffer, int length) {
    BPETrainerImpl *thisImpl = (BPETrainerImpl*)this;
    Map *wordDataMap = thisImpl->wordDataMap;
    List *wordDataList = thisImpl->wordDataList;
    Tokenizer *tokenizer = thisImpl->tokenizer;
    String *token = createStringWithRange(buffer, 0, length);

    if (wordDataMap->containsKey(wordDataMap, token)) {
        Word *word = wordDataMap->get(wordDataMap, token);
        word->frequency++;
        releaseString(token);
    } else {
        Word *word = tokenizer->buildWord(tokenizer, token);
        wordDataMap->put(wordDataMap, token, word);
        wordDataList->add(wordDataList, token);
    }
}

static bool isCharacter(char character) {
    if (character >= 'A' && character <= 'Z') {
        return true;
    }

    if (character >= 'a' && character <= 'z') {
        return true;
    }

    if (character >= '0' && character <= '9') {
        return true;
    }

    return false;
}

static bool isPunctuation(char character) {
    if (character == ',' || character == '.' || character == '!' || character == '?' || character == ':' || 
        character == ';' || character == '(' || character == ')' || character == '[' || character == ']' ||
        character == '{' || character == '}' || character == '"' || character == '<' || character == '>' ||
        character == '|' || character == '\'' || character == '-') {
        return true;
    }
    return false;
}