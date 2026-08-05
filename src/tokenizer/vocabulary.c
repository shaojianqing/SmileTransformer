#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../logger/logger.h"
#include "../json/json.h"
#include "../filesys/filereader.h"
#include "../filesys/filewriter.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"
#include "../printer/printer.h"
#include "../datatype/datatype.h"
#include "../datatype/integertype.h"
#include "../datatype/stringtype.h"
#include "../datastruct/arraylist.h"
#include "../datastruct/hashmap.h"
#include "../datastruct/queue.h"

#include "tokenutils.h"
#include "mergerule.h"
#include "vocabulary.h"

#define UNDEFINED_SYMBOL_ID   -1

#define WORD_MAXIMUM_COUNT              50000
#define PAIR_WORD_INIT_COUNT            1000
#define MAX_DECODE_BUFFER_LENGTH        4096
#define MAX_MERGE_RULE_LENGTH           256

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

    List *mergeRuleList;

    Map *mergeRuleMap;
};

extern Logger logger;

static void addWordToken(Vocabulary *this, Word *word);

static Word* createWordToken(Vocabulary *this, String *token);

static bool containWordToken(Vocabulary *this, String *token);

static Word* getWordByToken(Vocabulary *this, String *token);

static bool trainFinished(Vocabulary *this);

static void startProcessTrain(Vocabulary *this);

static void saveVocabulary(Vocabulary *this, char *filepath);

static void loadVocabulary(Vocabulary *this, char *filepath);

static void saveMergeRule(Vocabulary *this, char *filepath);

static void loadMergeRule(Vocabulary *this, char *filepath);

static List* encodeTokenize(Vocabulary *this, String *text);

static String* decodeTokenize(Vocabulary *this, List *tokenIdList);

static void buildSymbolPairState(Vocabulary *this);

static void trainSymbolPairState(Vocabulary *this);

static void performWordSymbolMerge(Vocabulary *this, Word *word);

static int buildCharacterSymbol(Vocabulary *this, char character);

static int buildPairSymbol(Vocabulary *this, PairState *pairState);

static void printWordStatData(Vocabulary *this);

static void addWordOccurance(PairState *this, Word *word, int position);

static MergeRule* parseMergeRule(Vocabulary *this, int rank, char *buffer, int maxBufferSize);

static void updateWordSymbolIncreament(Vocabulary *this, Occurance *occurance, PairState *pairState);

static Pair* createSymbolPair(int leftSymbolId, int rightSymbolId);

static PairState* createSymbolPairState(Pair *pair);

static int PairStateIndexGetter(Object *obj);

static void PairStateIndexSetter(Object *obj, int index);

static void releasePairState(PairState *pairState);

Vocabulary* createVocabulary(int maxSymbolCount) {
    VocabularyImpl *impl = (VocabularyImpl*)allocate(sizeof(VocabularyImpl));
    impl->base.addWordToken = addWordToken;
    impl->base.createWordToken = createWordToken;
    impl->base.containWordToken = containWordToken;
    impl->base.getWordByToken = getWordByToken;
    impl->base.trainFinished = trainFinished;
    impl->base.startProcessTrain = startProcessTrain;
    impl->base.loadVocabulary = loadVocabulary;
    impl->base.saveVocabulary = saveVocabulary;
    impl->base.loadMergeRule = loadMergeRule;
    impl->base.saveMergeRule = saveMergeRule;
    impl->base.encodeTokenize = encodeTokenize;
    impl->base.decodeTokenize = decodeTokenize;
    impl->base.printWordStatData = printWordStatData;

    impl->idSequence = 0;
    impl->symbolCount = 0;
    impl->maxSymbolLimit = maxSymbolCount;
    impl->symbols = (Symbol*)allocate(sizeof(Symbol)*maxSymbolCount);
    impl->textSymbolMap = createHashMap(StringHashCode, StringEqualFun, maxSymbolCount);

    impl->tokenDataList = createArrayList(StringEqualFun, WORD_MAXIMUM_COUNT);
    impl->wordDataList = createArrayList(WordEqualFunc, WORD_MAXIMUM_COUNT);
    impl->wordDataMap = createHashMap(StringHashCode, StringEqualFun, WORD_MAXIMUM_COUNT);
    impl->mergeRuleList = createArrayList(MergeRuleEqualFunc, maxSymbolCount);
    impl->mergeRuleMap = createHashMap(PairHashCode, PairEqualFunc, maxSymbolCount);

    impl->pairDataList = createArrayList(PairEqualFunc, maxSymbolCount);
    impl->pairStateList = createArrayList(PairStateEqualFunc, maxSymbolCount);
    impl->pairStateMap = createHashMap(PairHashCode, PairEqualFunc, maxSymbolCount);
    impl->pairStateQueue = createIndexedPriorityQueue(PairStateCompareFunc, 
                                                      PairStateIndexGetter, PairStateIndexSetter, maxSymbolCount);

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
        word->symbolIds[i] = buildCharacterSymbol(this, character);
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

static void startProcessTrain(Vocabulary *this) {
    buildSymbolPairState(this);
    trainSymbolPairState(this);
}

static void saveVocabulary(Vocabulary *this, char *filepath) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;

    Json *vocabularyItem = createJsonObject();
    for (int i=0;i<thisImpl->symbolCount;++i) {
        Symbol symbol = thisImpl->symbols[i];
        Json *symbolIdItem = createJsonNumber(symbol.id);
        addJsonItemToObject(vocabularyItem, symbol.text, symbolIdItem);
    }

    char *vocabularyJson = printJson(vocabularyItem);
    deleteJson(vocabularyItem);

    FileWriter *fileWriter = createFileWriter(filepath, "w");
    fileWriter->writeStringBuffer(fileWriter, vocabularyJson);
    cloaseFileWriter(fileWriter);

    printMessage(WHITE, "Save vocabulary content successfully!");
}

static void loadVocabulary(Vocabulary *this, char *filepath) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    Map* textSymbolMap = thisImpl->textSymbolMap;

    FileReader *fileReader = createFileReader(filepath, "r");
    char *content = fileReader->readCharString(fileReader);
    closeFileReader(fileReader);
    Json *vocabularyJson = parseJson(content);
    release(content);

    Json *element = getChild(vocabularyJson);
    while(element != NULL) {
        char *name = getString(element);
        int index = (int)getJsonNumberValue(element);
        thisImpl->symbols[index].id = index;
        thisImpl->symbols[index].length = strlen(name);
        strcpy(thisImpl->symbols[index].text, name);
        thisImpl->symbolCount++;

        String *symbolText = createString(thisImpl->symbols[index].text);
        Integer *symbolId = createInteger(thisImpl->symbols[index].id);
        textSymbolMap->put(textSymbolMap, symbolText, symbolId);

        element = getNext(element);
    }
    deleteJson(vocabularyJson);
    printMessage(WHITE, "Load vocabulary content successfully!");
}

static void saveMergeRule(Vocabulary *this, char *filepath) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    List* mergeRuleList = thisImpl->mergeRuleList;
    Symbol *symbolList = thisImpl->symbols;

    FileWriter *fileWriter = createFileWriter(filepath, "w");

    int mergeRuleCount = mergeRuleList->getSize(mergeRuleList);
    for (int i=0;i<mergeRuleCount;++i) {
        MergeRule *mergeRule = mergeRuleList->get(mergeRuleList, i);
        Symbol leftSymbol = symbolList[mergeRule->leftSymbolId];
        Symbol rightSymbol = symbolList[mergeRule->rightSymbolId];

        fileWriter->printfFile(fileWriter, "%s\t%s\n", leftSymbol.text, rightSymbol.text);
    }
    cloaseFileWriter(fileWriter);
    printMessage(WHITE, "Save merge rule content successfully!");
}

static void loadMergeRule(Vocabulary *this, char *filepath) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    if (thisImpl->symbolCount == 0) {
        printMessage(RED, "Symbol has not been loaded yet, can not load merge rule currently!");
        return;
    }

    List *mergeRuleList = thisImpl->mergeRuleList;
    Map *mergeRuleMap = thisImpl->mergeRuleMap;

    FileReader *fileReader = createFileReader(filepath, "r");
    char lineBuffer[MAX_MERGE_RULE_LENGTH];
    int rank = 0;
    while (true) {
        int readCount = fileReader->readLine(fileReader, lineBuffer, 256);
        if (readCount >= 0) {
            MergeRule *mergeRule = parseMergeRule(this, rank, lineBuffer, readCount);
            Pair *pair = createSymbolPair(mergeRule->leftSymbolId, mergeRule->rightSymbolId);
            mergeRuleList->add(mergeRuleList, mergeRule);
            mergeRuleMap->put(mergeRuleMap, pair, mergeRule);
        } else if (readCount == -1) {
            break;
        }
        rank++;
    }
    closeFileReader(fileReader);
    printMessage(WHITE, "Load merge rule content successfully!");
}

static MergeRule* parseMergeRule(Vocabulary *this, int rank, char *buffer, int maxBufferSize) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    Map *textSymbolMap = thisImpl->textSymbolMap;

    char textBuffer[MAX_MERGE_RULE_LENGTH];
    String *leftSymbolText = NULL;
    String *rightSymbolText = NULL;

    int index = 0;
    for (int i=0;i<=maxBufferSize;++i) {
        if (isCharacter(buffer[i]) || buffer[i] == ' ') {
            textBuffer[index] = buffer[i];
            index++;
        } else if (buffer[i] == '\t') {
            textBuffer[index] = '\0';
            leftSymbolText = createString(textBuffer);
            index = 0;
        } else if (buffer[i] == '\0') {
            textBuffer[index] = '\0';
            rightSymbolText = createString(textBuffer);
            index = 0;
            break;
        } else if (buffer[i] == '#') {
            continue;
        }
    }

    String *newSymbolText = leftSymbolText->catString(leftSymbolText, rightSymbolText);

    Integer *leftSymbolId = textSymbolMap->get(textSymbolMap, leftSymbolText);
    Integer *rightSymbolId = textSymbolMap->get(textSymbolMap, rightSymbolText);
    Integer *newSymbolId = textSymbolMap->get(textSymbolMap, newSymbolText);

    releaseString(leftSymbolText);
    releaseString(rightSymbolText);
    releaseString(newSymbolText);

    MergeRule *mergeRule = createMergeRule(rank, leftSymbolId->getValue(leftSymbolId), rightSymbolId->getValue(rightSymbolId));
    mergeRule->newSymbolId = newSymbolId->getValue(newSymbolId);

    return mergeRule;
}

static List* encodeTokenize(Vocabulary *this, String *text) {
    Word *word = this->createWordToken(this, text);
    List* symbolIdList = createArrayList(IntegerEqualFun, 64);

    performWordSymbolMerge(this, word);

    int symbolCount = word->symbolCount;
    for (int i=0;i<symbolCount;++i) {
        Integer *symbolId = createInteger(word->symbolIds[i]);
        symbolIdList->add(symbolIdList, symbolId);
    }
    return symbolIdList;
}

static String* decodeTokenize(Vocabulary *this, List *tokenList) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;

    int decodeIndex = 0;
    char decodeBuffer[MAX_DECODE_BUFFER_LENGTH];
    int tokenCount = tokenList->getSize(tokenList);
    for (int i=0;i<tokenCount;++i) {
        Integer *tokenId = tokenList->get(tokenList, i);
        int tokenIndex = tokenId->getValue(tokenId);
        Symbol symbol = thisImpl->symbols[tokenIndex];

        for (int j=0;j<symbol.length;++j) {
            decodeBuffer[decodeIndex] = symbol.text[j];
            if (decodeIndex == MAX_DECODE_BUFFER_LENGTH) {
                break;
            }
            decodeIndex++;
        }

        if (decodeIndex == MAX_DECODE_BUFFER_LENGTH) {
            break;
        }
    }

    return createStringWithRange(decodeBuffer, 0, decodeIndex);
}

static void buildSymbolPairState(Vocabulary *this) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    List *wordDataList = thisImpl->wordDataList;
    List *pairDataList = thisImpl->pairDataList;
    List *pairStateList = thisImpl->pairStateList;
    List *mergeRuleList = thisImpl->mergeRuleList;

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
                pairStateQueue->push(pairStateQueue, symbolPairState);
            } else {
                PairState *symbolPairState = pairStateMap->get(pairStateMap, symbolPair);
                symbolPairState->addWordOccurance(symbolPairState, word, j);
                pairStateQueue->adjust(pairStateQueue, symbolPairState);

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
        PairState *symbolPairState = pairStateQueue->poll(pairStateQueue);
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
    List *mergeRuleList = thisImpl->mergeRuleList;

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

    int rank = mergeRuleList->getSize(mergeRuleList);
    MergeRule *mergeRule = createMergeRule(rank, leftSymbolId, rightSymbolId);
    mergeRule->newSymbolId = newSymbolId->getValue(newSymbolId);
    mergeRuleList->add(mergeRuleList, mergeRule);

    thisImpl->symbolCount++;
    thisImpl->idSequence++;

    logger.info("new symbol merged:[id:%d,text:%s] with pair:[(id:%d,text:%s), (id:%d,text:%s)] and frequency:%d.",
                newSymbolIndex, buffer, leftSymbol.id, leftSymbol.text, rightSymbol.id, rightSymbol.text, pairState->frequency);

    return newSymbolIndex;
}

static void printWordStatData(Vocabulary *this) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;

    int totalSymbolCount = thisImpl->symbolCount;
    for (int i=0;i<totalSymbolCount;++i) {
        Symbol symbol = thisImpl->symbols[i];
        printf("[symbol id:%d] ====> [%s]\n", symbol.id, symbol.text);
    }

    List *mergeRuleList = thisImpl->mergeRuleList;
    int totalRuleCount = mergeRuleList->getSize(mergeRuleList);
    for (int i=0;i<totalRuleCount;++i) {
        MergeRule *mergeRule = mergeRuleList->get(mergeRuleList, i);
        printf("[merge rule rank:%d] ====> [leftSymbolId:%d, rightSymbolId:%d, newSymbolId:%d]\n", 
            mergeRule->rank, mergeRule->leftSymbolId, mergeRule->rightSymbolId, mergeRule->newSymbolId);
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
                pairStateQueue->push(pairStateQueue, leftNewPairState);
            } else {
                PairState *leftNewPairState = pairStateMap->get(pairStateMap, leftNewPair);
                leftNewPairState->addWordOccurance(leftNewPairState, word, i-1);

                pairStateQueue->adjust(pairStateQueue, leftNewPairState);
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
                pairStateQueue->push(pairStateQueue, rightNewPairState);
            } else {
                PairState *rightNewPairState = pairStateMap->get(pairStateMap, rightNewPair);
                rightNewPairState->addWordOccurance(rightNewPairState, word, i);

                pairStateQueue->adjust(pairStateQueue, rightNewPairState);
                release(rightNewPair);
            }
        }
    }
}

static void performWordSymbolMerge(Vocabulary *this, Word *word) {
    VocabularyImpl *thisImpl = (VocabularyImpl*)this;
    Map *mergeRuleMap = thisImpl->mergeRuleMap;

    for (int i=0;i<word->symbolCount-1;) {
        int leftSymbolId = word->symbolIds[i];
        int rightSymbolId = word->symbolIds[i+1];

        Pair *pair = createSymbolPair(leftSymbolId, rightSymbolId);
        MergeRule *mergeRule = mergeRuleMap->get(mergeRuleMap, pair);
        if (mergeRule != NULL) {
            word->symbolIds[i] = mergeRule->newSymbolId;
            for (int j=i+1;j<word->symbolCount-1;++j) {
                word->symbolIds[j] = word->symbolIds[j+1];
            }
            word->symbolCount--;
        } else {
            ++i;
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

static int PairStateIndexGetter(Object *obj) {
    PairState *pairState = (PairState*)obj;
    return pairState->queueIndex;
}

static void PairStateIndexSetter(Object *obj, int index) {
    PairState *pairState = (PairState*)obj;
    pairState->queueIndex = index;
}