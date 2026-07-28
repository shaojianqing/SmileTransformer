#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../logger/logger.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"
#include "../datatype/datatype.h"
#include "../datatype/integertype.h"
#include "../datatype/stringtype.h"
#include "../datastruct/arraylist.h"
#include "../datastruct/hashmap.h"
#include "../datastruct/queue.h"

#include "vocabulary.h"

#define UNDEFINED_SYMBOL_ID   -1

#define WORD_MAXIMUM_COUNT    50000
#define PAIR_WORD_INIT_COUNT  1000

typedef struct VocabularyImpl VocabularyImpl;

struct VocabularyImpl {

    Vocabulary base;

    int idSequence;

    Symbol *symbols;

    int symbolCount;

    int maxSymbolLimit;

    Map *textSymbolMap;

    List *tokenDataList;

    List *wordDataList;

    Map *wordDataMap;

    List *pairDataList;

    List *pairStateList;

    Map *pairStateMap;

    Queue *pairStateQueue;
};

extern Logger logger;

static void addWordToken(Vocabulary *this, Word *word);

static Word* createWordToken(Vocabulary *this, String *token);

static bool containWordToken(Vocabulary *this, String *token);

static Word* getWordByToken(Vocabulary *this, String *token);

static bool trainFinished(Vocabulary *this);

static void processTrain(Vocabulary *this);

static void buildSymbolPairState(Vocabulary *this);

static void trainSymbolPairState(Vocabulary *this);

static int buildCharacterSymbol(Vocabulary *this, char character);

static int buildPairSymbol(Vocabulary *this, PairState *pairState);

static void printWordStatData(Vocabulary *this);

static void addWordOccurance(PairState *this, Word *word, int position);

static void updateWordSymbolIncreament(Vocabulary *this, Occurance *occurance, PairState *pairState);

static Pair* createSymbolPair(int leftSymbolId, int rightSymbolId);

static PairState* createSymbolPairState(Pair *pair);

static void releasePairState(PairState *pairState);

Vocabulary* createVocabulary(int maxSymbolCount) {
    VocabularyImpl *impl = (VocabularyImpl*)allocate(sizeof(VocabularyImpl));
    impl->base.addWordToken = addWordToken;
    impl->base.createWordToken = createWordToken;
    impl->base.containWordToken = containWordToken;
    impl->base.getWordByToken = getWordByToken;
    impl->base.trainFinished = trainFinished;
    impl->base.processTrain = processTrain;
    impl->base.buildCharacterSymbol = buildCharacterSymbol;
    impl->base.printWordStatData = printWordStatData;

    impl->idSequence = 0;
    impl->symbolCount = 0;
    impl->maxSymbolLimit = maxSymbolCount;
    impl->symbols = (Symbol*)allocate(sizeof(Symbol)*maxSymbolCount);
    impl->textSymbolMap = createHashMap(StringHashCode, StringEqualFun, maxSymbolCount);

    impl->tokenDataList = createArrayList(StringEqualFun, WORD_MAXIMUM_COUNT);
    impl->wordDataList = createArrayList(WordEqualFunc, WORD_MAXIMUM_COUNT);
    impl->wordDataMap = createHashMap(StringHashCode, StringEqualFun, WORD_MAXIMUM_COUNT);

    impl->pairDataList = createArrayList(PairEqualFunc, maxSymbolCount);
    impl->pairStateList = createArrayList(PairStateEqualFunc, maxSymbolCount);
    impl->pairStateMap = createHashMap(PairHashCode, PairEqualFunc, maxSymbolCount);
    impl->pairStateQueue = createPriorityQueue(PairStateCompareFunc, maxSymbolCount);

    return (Vocabulary*)impl;
}

static void addWordToken(Vocabulary *this, Word *word) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    Map *wordDataMap = thisImpl->wordDataMap;
    List *wordDataList = thisImpl->wordDataList;
    List *tokenDataList = thisImpl->tokenDataList;
    
    wordDataList->add(wordDataList, word);
    wordDataMap->put(wordDataMap, word->token, word);
    tokenDataList->add(tokenDataList, word->token);
}

static Word* createWordToken(Vocabulary *this, String *token) {
    Word *word = (Word*)allocate(sizeof(Word));
    word->token = token;
    word->frequency = 1;

    char *tokenValue = token->getValue(token);
    int symbolCount = strlen(tokenValue);
    word->symbolCount = symbolCount;
    word->symbolIds = (int*)allocate(sizeof(int)*symbolCount);

    for (int i=0;i<symbolCount;++i) {
        char character = tokenValue[i];
        word->symbolIds[i] = this->buildCharacterSymbol(this, character);
    }

    return word;
}

static bool containWordToken(Vocabulary *this, String *token) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    Map *wordDataMap = thisImpl->wordDataMap;
    return wordDataMap->containsKey(wordDataMap, token);
}

static Word* getWordByToken(Vocabulary *this, String *token) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    Map *wordDataMap = thisImpl->wordDataMap;
    return wordDataMap->get(wordDataMap, token);
}

static bool trainFinished(Vocabulary *this) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    Queue *pairStateQueue = thisImpl->pairStateQueue;

    return (thisImpl->symbolCount >= thisImpl->maxSymbolLimit || 
            pairStateQueue->isEmpty(pairStateQueue));
}

static void processTrain(Vocabulary *this) {
    buildSymbolPairState(this);
    trainSymbolPairState(this);
}

static void buildSymbolPairState(Vocabulary *this) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    List *wordDataList = thisImpl->wordDataList;
    List *pairDataList = thisImpl->pairDataList;
    List *pairStateList = thisImpl->pairStateList;
    Map *pairStateMap = thisImpl->pairStateMap;
    Queue *pairStateQueue = thisImpl->pairStateQueue;

    int totalWordDataCount = wordDataList->getSize(wordDataList);
    for (int i=0;i<totalWordDataCount;++i) {
        Word *word = wordDataList->get(wordDataList, i);
        for (int j=0;j<word->symbolCount-1;++j) {
            
            int leftSymbolId = word->symbolIds[j];
            int rightSymbolId = word->symbolIds[j+1];

            Pair *symbolPair = createSymbolPair(leftSymbolId, rightSymbolId);
            if (!pairStateMap->containsKey(pairStateMap, symbolPair)) {
                PairState *symbolPairState = createSymbolPairState(symbolPair);
                pairStateMap->put(pairStateMap, symbolPair, symbolPairState);
                symbolPairState->addWordOccurance(symbolPairState, word, j);

                pairDataList->add(pairDataList, symbolPair);
                pairStateList->add(pairStateList, symbolPairState);
                symbolPairState->queueIndex = pairStateQueue->push(pairStateQueue, symbolPairState);
            } else {
                PairState *symbolPairState = pairStateMap->get(pairStateMap, symbolPair);
                symbolPairState->addWordOccurance(symbolPairState, word, j);
                pairStateQueue->adjust(pairStateQueue, symbolPairState, symbolPairState->queueIndex);

                release(symbolPair);
            }
        }
    }
}

static void trainSymbolPairState(Vocabulary *this) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    Queue *pairStateQueue = thisImpl->pairStateQueue;
    List *pairDataList = thisImpl->pairDataList;
    Map *pairStateMap = thisImpl->pairStateMap;
    List *pairStateList = thisImpl->pairStateList;

    while(!this->trainFinished(this)) {
        PairState *symbolPairState = pairStateQueue->offer(pairStateQueue);
        if (symbolPairState != NULL) {
            int newSymbolId = buildPairSymbol(this, symbolPairState);
            if (newSymbolId >= 0) {
                symbolPairState->pair->newSymbolId = newSymbolId;

                List *occuranceList = symbolPairState->occuranceList;
                int totalOccuranceCount = occuranceList->getSize(occuranceList);
                for (int i=totalOccuranceCount-1;i>=0;--i) {
                    Occurance *occurance = occuranceList->get(occuranceList, i);
                    updateWordSymbolIncreament(this, occurance, symbolPairState);
                }
            }

            pairDataList->remove(pairDataList, symbolPairState->pair);
            pairStateMap->remove(pairStateMap, symbolPairState->pair);
            pairStateList->remove(pairStateList, symbolPairState);

            releasePairState(symbolPairState);
        } else {
            break;
        }
    }
}

static int buildCharacterSymbol(Vocabulary *this, char character) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    char buffer[] = {character, '\0'};
    String *characterString = createString(buffer);
    Map *textSymbolMap = thisImpl->textSymbolMap;
    if (textSymbolMap->containsKey(textSymbolMap, characterString)) {
        Integer *symbolId = textSymbolMap->get(textSymbolMap, characterString);
        releaseString(characterString);
        return symbolId->getValue(symbolId);
    }

    Integer *newSymbolId = createInteger(thisImpl->idSequence);
    textSymbolMap->put(textSymbolMap, characterString, newSymbolId);
    int newSymbolIndex = newSymbolId->getValue(newSymbolId);

    thisImpl->symbols[newSymbolIndex].id = newSymbolIndex;
    thisImpl->symbols[newSymbolIndex].length = 1;
    thisImpl->symbols[newSymbolIndex].text[0] = character;
    thisImpl->symbols[newSymbolIndex].text[1] = '\0';
    thisImpl->symbolCount++;
    thisImpl->idSequence++;

    return newSymbolIndex;
}

static int buildPairSymbol(Vocabulary *this, PairState *pairState) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    Map *textSymbolMap = thisImpl->textSymbolMap;

    Pair *symbolPair = pairState->pair;
    int leftSymbolId = symbolPair->leftSymbolId;
    int rightSymbolId = symbolPair->rightSymbolId;

    Symbol leftSymbol = thisImpl->symbols[leftSymbolId];
    Symbol rightSymbol = thisImpl->symbols[rightSymbolId];

    Integer *newSymbolId = createInteger(thisImpl->idSequence);
    int newSymbolIndex = newSymbolId->getValue(newSymbolId);

    int newSymbolLength = leftSymbol.length + rightSymbol.length;
    if (newSymbolLength >= MAX_SYMBOL_LENGTH) {
        return -1;
    }

    thisImpl->symbols[newSymbolIndex].id = newSymbolIndex;
    thisImpl->symbols[newSymbolIndex].length = leftSymbol.length + rightSymbol.length;

    char *buffer = thisImpl->symbols[newSymbolIndex].text;
    memcpy(buffer, leftSymbol.text, leftSymbol.length);
    memcpy(buffer + leftSymbol.length, rightSymbol.text, rightSymbol.length);
    buffer[leftSymbol.length + rightSymbol.length] = '\0';

    String *pairString = createString(buffer);
    textSymbolMap->put(textSymbolMap, pairString, newSymbolId);

    thisImpl->symbolCount++;
    thisImpl->idSequence++;

    logger.info("new symbol merged:[id:%d,text:%s] with pair:[(id:%d,text:%s), (id:%d,text:%s)] and frequency:%d.",
                newSymbolIndex, buffer, leftSymbol.id, leftSymbol.text, rightSymbol.id, rightSymbol.text, pairState->frequency);

    return newSymbolIndex;
}

static void printWordStatData(Vocabulary *this) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    Map *wordDataMap = thisImpl->wordDataMap;
    List *tokenDataList = thisImpl->tokenDataList;
    int totalTokenCount = tokenDataList->getSize(tokenDataList);
    for (int i=0;i<totalTokenCount;++i) {
        String *token = tokenDataList->get(tokenDataList, i);
        Word *word = wordDataMap->get(wordDataMap, token);

        printf("%s ====> [%d]\n", token->getValue(token), word->frequency);
    }

    printf("\ntotal word count ====> [%d]\n\n", totalTokenCount);

    int totalSymbolCount = thisImpl->idSequence;
    for (int i=0;i<totalSymbolCount;++i) {
        Symbol symbol = thisImpl->symbols[i];
        printf("[symbol id:%d] ====> [%s]\n", symbol.id, symbol.text);
    }
}

static Pair* createSymbolPair(int leftSymbolId, int rightSymbolId) {
    Pair *pair = (Pair*)allocate(sizeof(Pair));
    pair->leftSymbolId = leftSymbolId;
    pair->rightSymbolId = rightSymbolId;
    pair->newSymbolId = UNDEFINED_SYMBOL_ID;

    return pair;
}

static PairState* createSymbolPairState(Pair *pair) {
    PairState *pairState = (PairState*)allocate(sizeof(PairState));
    pairState->pair = pair;
    pairState->addWordOccurance = addWordOccurance;
    pairState->occuranceList = createArrayList(OccuranceEqualFunc, PAIR_WORD_INIT_COUNT);
    pairState->frequency = 0;

    return pairState;
}

static void addWordOccurance(PairState *this, Word *word, int position) {
    this->frequency += word->frequency;
    List *occuranceList = this->occuranceList;
    Occurance *occurance = (Occurance*)allocate(sizeof(Occurance));
    occurance->word = word;
    occurance->position = position;
    occuranceList->add(occuranceList, occurance);
}

static void updateWordSymbolIncreament(Vocabulary *this, Occurance *occurance, PairState *pairState) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    Queue *pairStateQueue = thisImpl->pairStateQueue;
    List *pairDataList = thisImpl->pairDataList;
    Map *pairStateMap = thisImpl->pairStateMap;
    List *pairStateList = thisImpl->pairStateList;


    Word *word = occurance->word;
    Pair *pair = pairState->pair;
    for (int i=0;i<word->symbolCount-1;i++) {

        int i = occurance->position;
        word->symbolIds[i] = pair->newSymbolId;
        for (int j=i+1;j<word->symbolCount-1;++j) {
            word->symbolIds[j] = word->symbolIds[j+1];
        }
        word->symbolCount--;

        if (i>0) {
            Pair *leftNewPair = createSymbolPair(word->symbolIds[i-1], word->symbolIds[i]);
            if (!pairStateMap->containsKey(pairStateMap, leftNewPair)) {
                PairState *leftNewPairState = createSymbolPairState(leftNewPair);
                leftNewPairState->addWordOccurance(leftNewPairState, word, i-1);

                pairDataList->add(pairDataList, leftNewPair);
                pairStateList->add(pairStateList, leftNewPairState);
                pairStateMap->put(pairStateMap, leftNewPair, leftNewPairState);
                leftNewPairState->queueIndex = pairStateQueue->push(pairStateQueue, leftNewPairState);
            } else {
                PairState *leftNewPairState = pairStateMap->get(pairStateMap, leftNewPair);
                leftNewPairState->addWordOccurance(leftNewPairState, word, i-1);

                pairStateQueue->adjust(pairStateQueue, leftNewPairState, leftNewPairState->queueIndex);
                release(leftNewPair);
            }
        }

        if (i<word->symbolCount-1) {
            Pair *rightNewPair = createSymbolPair(word->symbolIds[i], word->symbolIds[i+1]);
            if (!pairStateMap->containsKey(pairStateMap, rightNewPair)) {
                PairState *rightNewPairState = createSymbolPairState(rightNewPair);
                rightNewPairState->addWordOccurance(rightNewPairState, word, i);

                pairDataList->add(pairDataList, rightNewPair);
                pairStateList->add(pairStateList, rightNewPairState);
                pairStateMap->put(pairStateMap, rightNewPair, rightNewPairState);
                rightNewPairState->queueIndex = pairStateQueue->push(pairStateQueue, rightNewPairState);
            } else {
                PairState *rightNewPairState = pairStateMap->get(pairStateMap, rightNewPair);
                rightNewPairState->addWordOccurance(rightNewPairState, word, i);

                pairStateQueue->adjust(pairStateQueue, rightNewPairState, rightNewPairState->queueIndex);
                release(rightNewPair);
            }
        }
    }
}

static void releasePairState(PairState *pairState) {
    if (pairState != NULL) {
        List* occuranceList = pairState->occuranceList;
        int totalOccuraneCount = occuranceList->getSize(occuranceList);
        for (int i=0;i<totalOccuraneCount;++i) {
            Occurance *occurance = occuranceList->get(occuranceList, i);
            release(occurance);
        }

        releaseArrayList(pairState->occuranceList);
        release(pairState->pair);
        release(pairState);
    }
}

int PairHashCode(Object *object) {
    Pair *pair = (Pair*)object;
    if (pair == NULL) {
        return 0;
    }

    int leftSymbolId = pair->leftSymbolId;
    int rightSymbolId = pair->rightSymbolId;

    return leftSymbolId * 31 + rightSymbolId;
}

bool PairEqualFunc(Object *object1, Object *object2) {
    Pair *pair1 = (Pair*)object1;
    Pair *pair2 = (Pair*)object2;
    if (pair1 == pair2) {
        return true;
    }

    if (pair1 == NULL && pair2 == NULL) {
        return true;
    }

    if (pair1 != NULL && pair2 != NULL) {
        return (pair1->leftSymbolId == pair2->leftSymbolId && 
            pair1->rightSymbolId == pair2->rightSymbolId);
    }

    return false;
}

bool WordEqualFunc(Object *object1, Object *object2) {
    Word *word1 = (Word*)object1;
    Word *word2 = (Word*)object2;

    if (word1 == word2) {
        return true;
    }

    if (word1 == NULL && word2 == NULL) {
        return true;
    }

    if (word1 != NULL && word2 != NULL) {
        String *token1 = word1->token;
        String *token2 = word2->token;

        return StringEqualFun(token1, token2);
    }

    return false;
}

bool PairStateEqualFunc(Object *object1, Object *object2) {
    PairState *pairState1 = (PairState*)object1;
    PairState *pairState2 = (PairState*)object2;

    if (pairState1 == pairState2) {
        return true;
    }

    if (pairState1 == NULL && pairState2 == NULL) {
        return true;
    }

    if (pairState1 != NULL && pairState2 != NULL) {
        Pair *pair1 = pairState1->pair;
        Pair *pair2 = pairState2->pair;

        return PairEqualFunc(pair1, pair2);
    }

    return false;
}

bool OccuranceEqualFunc(Object *object1, Object *object2) {
    Occurance *occurance1 = (Occurance*)object1;
    Occurance *occurance2 = (Occurance*)object2;

    if (occurance1 == occurance2) {
        return true;
    }

    if (occurance1 == NULL && occurance2 == NULL) {
        return true;
    }

    if (WordEqualFunc(occurance1->word, occurance2->word)) {
        return occurance1->position == occurance2->position;
    }

    return false;
}

int PairStateCompareFunc(Object *object1, Object *object2) {
    PairState *pairState1 = (PairState*)object1;
    PairState *pairState2 = (PairState*)object2;

    if (pairState1 == pairState2) {
        return 0;
    }

    if (pairState1 == NULL && pairState2 == NULL) {
        return 0;
    }

    if (pairState1 != NULL && pairState2 != NULL) {
        if (pairState1->frequency > pairState2->frequency) {
            return 1;
        } else if (pairState1->frequency < pairState2->frequency) {
            return -1;
        } else {
            return 0;
        }
    }

    return 0;
}