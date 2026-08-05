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
#include "../filesys/filereader.h"

#include "tokenutils.h"
#include "vocabulary.h"
#include "tokenizer.h"
#include "bpetrainer.h"

#define READ                  "r"
#define MAX_WORD_LENGTH       1025
#define MAX_LINE_LENGTH       2049

typedef struct BPETrainerImpl BPETrainerImpl;

struct BPETrainerImpl {

    BPETrainer base;

    Tokenizer *tokenizer;

    Vocabulary *vocabulary;
};

static void buildWord(BPETrainer *this, char *buffer, int length);

static void startReadLine(BPETrainer *this, char *filepath);

static void startTrainVocabulary(BPETrainer *this);

static bool saveVocabulary(BPETrainer *this, char *filepath);

static bool loadVocabulary(BPETrainer *this, char *filepath);

static bool saveMergeRule(BPETrainer *this, char *filepath);

static bool loadMergeRule(BPETrainer *this, char *filepath);

static void printWordStat(BPETrainer *this);

static void readLine(BPETrainer *this, char *lineBuffer, int limit);

static char lineBuffer[MAX_LINE_LENGTH];

static char wordBuffer[MAX_WORD_LENGTH];

static BPETrainer *bpeTrainer;

void initBPETrainerFacility() {
    BPETrainerImpl *impl = (BPETrainerImpl *)allocate(sizeof(BPETrainerImpl));
    impl->base.startReadLine = startReadLine;
    impl->base.startTrainVocabulary = startTrainVocabulary;
    impl->base.loadVocabulary = loadVocabulary;
    impl->base.saveVocabulary = saveVocabulary;
    impl->base.loadMergeRule = loadMergeRule;
    impl->base.saveMergeRule = saveMergeRule;
    impl->base.printWordStat = printWordStat;

    Tokenizer *tokenizer = getTokenizer();
    impl->tokenizer = tokenizer;
    impl->vocabulary = tokenizer->getVocabulary(tokenizer);

    bpeTrainer = (BPETrainer*)impl;
}

BPETrainer *getBPETrainer() {
    return bpeTrainer;
}

static void startReadLine(BPETrainer *this, char *filepath) {
    FileReader *fileReader = createFileReader(filepath, READ);
    while (true) {
        int readCount = fileReader->readLine(fileReader, lineBuffer, 2048);
        if (readCount >= 0) {
            readLine(this, lineBuffer, readCount);
        } else if (readCount == -1) {
            break;
        }
    }
}

static void startTrainVocabulary(BPETrainer *this) {
    BPETrainerImpl *thisImpl = (BPETrainerImpl*)this;
    Vocabulary *vocabulary = thisImpl->vocabulary;

    vocabulary->startProcessTrain(vocabulary);
}

static void readLine(BPETrainer *this, char *lineBuffer, int limit) {

    ParseState state = NONE;
    int i=0, index = 0;
    while (i<limit) {
        char character = lineBuffer[i];
        if (isCharacter(character)) {
            state = WORD;
            wordBuffer[index] = character;
            index++;
        } else if (isSpace(character)) {
            if (state == WORD) {
                buildWord(this, wordBuffer, index);
                index = 0;
            }
            state = SPACE_PREFIX;
            wordBuffer[index] = character;
            index++;
        } else if (isPunctuation(character)) {
            if (state == WORD || state == SPACE_PREFIX) {
                buildWord(this, wordBuffer, index);
                index = 0;
            }
            state = PUNCTUATION;
            wordBuffer[0] = character;
            buildWord(this, wordBuffer, 1);
            index = 0;
        }

        if (i==limit-1 && index>0) {
            buildWord(this, wordBuffer, index);
            index = 0;
        }
        i++;
    }
}

static bool saveVocabulary(BPETrainer *this, char *filepath) {
    BPETrainerImpl *thisImpl = (BPETrainerImpl*)this;
    Vocabulary *vocabulary = thisImpl->vocabulary;

    vocabulary->saveVocabulary(vocabulary, filepath);

    return true;
}

static bool loadVocabulary(BPETrainer *this, char *filepath) {
    BPETrainerImpl *thisImpl = (BPETrainerImpl*)this;
    Vocabulary *vocabulary = thisImpl->vocabulary;

    vocabulary->loadVocabulary(vocabulary, filepath);

    return true;
}

static bool saveMergeRule(BPETrainer *this, char *filepath) {
    BPETrainerImpl *thisImpl = (BPETrainerImpl*)this;
    Vocabulary *vocabulary = thisImpl->vocabulary;

    vocabulary->saveMergeRule(vocabulary, filepath);

    return true;
}

static bool loadMergeRule(BPETrainer *this, char *filepath) {
    BPETrainerImpl *thisImpl = (BPETrainerImpl*)this;
    Vocabulary *vocabulary = thisImpl->vocabulary;

    vocabulary->loadMergeRule(vocabulary, filepath);

    return true;
}

static void printWordStat(BPETrainer *this) {
    BPETrainerImpl *thisImpl = (BPETrainerImpl*)this;
    Vocabulary *vocabulary = thisImpl->vocabulary;
    vocabulary->printWordStatData(vocabulary);
}

static void buildWord(BPETrainer *this, char *buffer, int length) {
    BPETrainerImpl *thisImpl = (BPETrainerImpl*)this;
    Vocabulary *vocabulary = thisImpl->vocabulary;

    String *token = createStringWithRange(buffer, 0, length);
    if (vocabulary->containWordToken(vocabulary, token)) {
        Word *word = vocabulary->getWordByToken(vocabulary, token);
        word->frequency++;
        releaseString(token);
    } else {
        Word *word = vocabulary->createWordToken(vocabulary, token);
        vocabulary->addWordToken(vocabulary, word);
    }
}