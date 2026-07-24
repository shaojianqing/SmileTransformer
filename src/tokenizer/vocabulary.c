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
#include "../datastruct/hashmap.h"

#include "vocabulary.h"

static int buildCharacterSymbol(Vocabulary *this, char character);

static Exception MemoryAllocException = {MemoryAllocExceptionType};

Vocabulary* createVocabulary(int maxSymbolCount) {
    Vocabulary *vocabulary = (Vocabulary*)allocate(sizeof(Vocabulary));
    if (vocabulary != NULL) {
        vocabulary->buildCharacterSymbol = buildCharacterSymbol;

        vocabulary->idSequence = 0;
        vocabulary->symbolCount = 0;
        vocabulary->symbols = (Symbol*)allocate(sizeof(Symbol)*maxSymbolCount);
        if (vocabulary->symbols == NULL) {
            release(vocabulary);
            throw(&MemoryAllocException, "can not allocate memory for symbol list creation.");
        }

        vocabulary->textSymbolMap = createHashMap(StringHashCode, StringEqualFun, maxSymbolCount);
        if (vocabulary->textSymbolMap == NULL) {
            release(vocabulary);
            release(vocabulary->textSymbolMap);
            throw(&MemoryAllocException, "can not allocate memory for text symbol map creation.");
        }
    }
    return vocabulary;
}

Word* createWord(String *token, Vocabulary *vocabulary) {
    Word *word = (Word*)allocate(sizeof(Word));
    if (word != NULL) {
        word->token = token;
        word->frequency = 1;

        char *tokenValue = token->getValue(token);
        int symbolCount = strlen(tokenValue);
        word->symbolCount = symbolCount;
        word->symbolIds = (int*)allocate(sizeof(int)*symbolCount);
        if (word->symbolIds == NULL) {
            release(word);
            throw(&MemoryAllocException, "can not allocate memory for word symbolIds creation.");
        }

        for (int i=0;i<symbolCount;++i) {
            char character = tokenValue[i];
            word->symbolIds[i] = vocabulary->buildCharacterSymbol(vocabulary, character);
        }
    } else {
        throw(&MemoryAllocException, "can not allocate memory for word creation.");
    }
    return word;
}

static int buildCharacterSymbol(Vocabulary *this, char character) {
    char buffer[] = {character, '\0'};
    String *characterString = createString(buffer);
    Map *textSymbolMap = this->textSymbolMap;
    if (textSymbolMap->containsKey(textSymbolMap, characterString)) {
        Integer *symbolId = textSymbolMap->get(textSymbolMap, characterString);
        releaseString(characterString);
        return symbolId->getValue(symbolId);
    }

    Integer *newSymbolId = createInteger(this->idSequence);
    textSymbolMap->put(textSymbolMap, characterString, newSymbolId);
    int newSymbolIndex = newSymbolId->getValue(newSymbolId);

    this->symbols[newSymbolIndex].id = newSymbolIndex;
    this->symbols[newSymbolIndex].length = 1;
    this->symbols[newSymbolIndex].text[0] = character;
    this->symbols[newSymbolIndex].text[1] = '\0';
    this->symbolCount++;
    this->idSequence++;

    return newSymbolIndex;
}