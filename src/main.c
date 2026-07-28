#include <stdio.h>

#include "common/common.h"
#include "common/constant.h"
#include "memory/memory.h"
#include "json/json.h"
#include "datatype/datatype.h"
#include "datatype/integertype.h"
#include "datatype/stringtype.h"
#include "command/command.h"
#include "datastruct/queue.h"
#include "logger/logger.h"
#include "datastruct/arraylist.h"
#include "generator/generator.h"
#include "exception/exception.h"
#include "tokenizer/vocabulary.h"
#include "tokenizer/tokenizer.h"
#include "tokenizer/bpetrainer.h"
#include "network/bias.h"
#include "network/vector.h"
#include "network/activator.h"

int main(int argc, char **argv) {

    initLoggerConfig();
    initRandomSeed();
    initExceptionStack();
    initActivatorMap();
    initCommandConfig();
    initTokenizerFacility();
    initBPETrainerFacility();
    
    showNetworkInfo();
    runCommandEvent();
}