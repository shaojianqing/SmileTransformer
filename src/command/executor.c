#include <stdio.h>
#include <stdlib.h>
#include <memory.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../logger/logger.h"
#include "../indicator/indicator.h"
#include "../exception/exception.h"
#include "../filesys/filereader.h"
#include "../datatype/datatype.h"
#include "../datatype/integertype.h"
#include "../datatype/stringtype.h"
#include "../datastruct/hashmap.h"
#include "../datastruct/arraylist.h"
#include "../generator/generator.h"
#include "../json/json.h"
#include "../printer/printer.h"
#include "../tokenizer/vocabulary.h"
#include "../tokenizer/bpetrainer.h"
#include "../tokenizer/tokenizer.h"
#include "../network/activator.h"
#include "../network/bias.h"
#include "../network/loss.h"
#include "../network/vector.h"
#include "../network/matrix.h"

#include "command.h"
#include "executor.h"

extern Logger logger;

void loadConfigExecutor(Command *command) {

    try {
        String *name = getCommandName(command);
        String *parameter = getCommandParam(command);
        
        printMessage(WHITE, "Transformer network has been constructed and initialized successfully^+^");
    } uncaught {
        Exception *ex = fetchException();
        printMessage(RED, ex->message);
        logger.error("load deep neural network config raise exception[type:%s,file:%s,line:%d,message:%s]", 
            ex->type, ex->filename, ex->line, ex->message);
    } end
}

void loadModelExecutor(Command *command) {
    try {
        String *name = getCommandName(command);
        String *parameter = getCommandParam(command);

        printf("execute command[name:%s, parameter:%s]\n", name->getValue(name), parameter->getValue(parameter));
        logger.info("execute command[name:%s, parameter:%s]\n", name->getValue(name), parameter->getValue(parameter));
    } uncaught {
        Exception *ex = fetchException();
        printMessage(RED, ex->message);
        logger.error("load network model raise exception[type:%s,file:%s,line:%d,message:%s]", 
            ex->type, ex->filename, ex->line, ex->message);
    } end
}

void saveModelExecutor(Command *command) {
    try {
        String *name = getCommandName(command);
        String *parameter = getCommandParam(command);

        printf("execute command[name:%s, parameter:%s]\n", name->getValue(name), parameter->getValue(parameter));
    } uncaught {
        Exception *ex = fetchException();
        printMessage(RED, ex->message);
        logger.error("save network model raise exception[type:%s,file:%s,line:%d,message:%s]", 
            ex->type, ex->filename, ex->line, ex->message);
    } end
}

void showModelExecutor(Command *command) {
    try {
        String *name = getCommandName(command);
        String *parameter = getCommandParam(command);

        printf("execute command[name:%s]\n", name->getValue(name));
        logger.info("execute command[name:%s]", name->getValue(name));
    } uncaught {
        Exception *ex = fetchException();
        printMessage(RED, ex->message);
        logger.error("show network model raise exception[type:%s,file:%s,line:%d,message:%s]", 
            ex->type, ex->filename, ex->line, ex->message);
    } end
}

void trainVocabExecutor(Command *command) {
    try {
        String *name = getCommandName(command);
        String *parameter = getCommandParam(command);

        char *filepath = parameter->getValue(parameter);
        BPETrainer *bpeTrainer = getBPETrainer();

        Indicator *indicator = createIndicator();
        indicator->startRunning(indicator, "Start reading tinystories file");
        bpeTrainer->startReadLine(bpeTrainer, filepath);
        indicator->stopRunning(indicator, "Finsih reading tinystories file");

        indicator->startRunning(indicator, "Start training vocabulary data");
        bpeTrainer->startTrainVocabulary(bpeTrainer);
        indicator->stopRunning(indicator, "Finsih training vocabulary data");

        //bpeTrainer->printWordStat(bpeTrainer);
    } uncaught {
        Exception *ex = fetchException();
        printMessage(RED, ex->message);
        logger.error("start train vocabulary raise exception[type:%s,file:%s,line:%d,message:%s]", 
            ex->type, ex->filename, ex->line, ex->message);
    } end
}

void loadVocabExecutor(Command *command) {
    try {
        String *name = getCommandName(command);
        String *parameter = getCommandParam(command);

        char *filepath = parameter->getValue(parameter);
        BPETrainer *bpeTrainer = getBPETrainer();
        bpeTrainer->loadVocabulary(bpeTrainer, filepath);
    } uncaught {
        Exception *ex = fetchException();
        printMessage(RED, ex->message);
        logger.error("save vocabulary raise exception[type:%s,file:%s,line:%d,message:%s]", 
            ex->type, ex->filename, ex->line, ex->message);
    } end
}

void saveVocabExecutor(Command *command) {
    try {
        String *name = getCommandName(command);
        String *parameter = getCommandParam(command);

        char *filepath = parameter->getValue(parameter);
        BPETrainer *bpeTrainer = getBPETrainer();
        bpeTrainer->saveVocabulary(bpeTrainer, filepath);
    } uncaught {
        Exception *ex = fetchException();
        printMessage(RED, ex->message);
        logger.error("save vocabulary raise exception[type:%s,file:%s,line:%d,message:%s]", 
            ex->type, ex->filename, ex->line, ex->message);
    } end
}

void loadMergeExecutor(Command *command) {
    try {
        String *name = getCommandName(command);
        String *parameter = getCommandParam(command);

        char *filepath = parameter->getValue(parameter);
        BPETrainer *bpeTrainer = getBPETrainer();
        bpeTrainer->loadMergeRule(bpeTrainer, filepath);
    } uncaught {
        Exception *ex = fetchException();
        printMessage(RED, ex->message);
        logger.error("save merge rule raise exception[type:%s,file:%s,line:%d,message:%s]", 
            ex->type, ex->filename, ex->line, ex->message);
    } end
}

void saveMergeExecutor(Command *command) {
    try {
        String *name = getCommandName(command);
        String *parameter = getCommandParam(command);

        char *filepath = parameter->getValue(parameter);
        BPETrainer *bpeTrainer = getBPETrainer();
        bpeTrainer->saveMergeRule(bpeTrainer, filepath);
    } uncaught {
        Exception *ex = fetchException();
        printMessage(RED, ex->message);
        logger.error("save merge rule raise exception[type:%s,file:%s,line:%d,message:%s]", 
            ex->type, ex->filename, ex->line, ex->message);
    } end
}

void inputTextExecutor(Command *command) {
    try {
        String *name = getCommandName(command);
        String *parameter = getCommandParam(command);

        Tokenizer *tokenizer = getTokenizer();
        char *content = parameter->getValue(parameter);
        List *tokenList = tokenizer->encodeToken(tokenizer, content);
        int tokenCount = tokenList->getSize(tokenList);
        printf("Output token list:[");
        for (int i=0;i<tokenCount;++i) {
            Integer *tokenId = tokenList->get(tokenList, i);
            printf("%d,",tokenId->getValue(tokenId));
        }
        printf("]\n\n");

        char *decodeResult = tokenizer->decodeToken(tokenizer, tokenList);
        printf("Decode Text:[%s]\n", decodeResult);

    } uncaught {
        Exception *ex = fetchException();
        printMessage(RED, ex->message);
        logger.error("input text raise exception[type:%s,file:%s,line:%d,message:%s]", 
            ex->type, ex->filename, ex->line, ex->message);
    } end
}

void showHelpExecutor(Command *command) {
    showCommandInfo();
}

void quitExecutor(Command *command) {
    printMessage(WHITE, "Hello Bye Bye^+^\n");
    exit(0);
}

ConfirmState loadConfigRequireConfirm(Command *command) {
    printMessage(YELLOW, "Do you really want to load config from file[Yes|No]??");
    return REQUIRED;
}

ConfirmState loadModelRequireConfirm(Command *command) {
    printMessage(YELLOW, "Do you really want to load model from file[Yes|No]??");
    return REQUIRED;
}

ConfirmState saveModelRequireConfirm(Command *command) {
    printMessage(YELLOW, "Do you really want to save model to file[Yes|No]??");
    return REQUIRED;
}

ConfirmState trainVocabRequireConfirm(Command *command) {
    printMessage(YELLOW, "Do you really want to start training vocabulary[Yes|No]??");
    return REQUIRED;
}

ConfirmState loadVocabRequireConfirm(Command *command) {
    printMessage(YELLOW, "Do you really want to load vocabulary[Yes|No]??");
    return REQUIRED; 
}

ConfirmState saveVocabRequireConfirm(Command *command) {
    printMessage(YELLOW, "Do you really want to save vocabulary[Yes|No]??");
    return REQUIRED;
}

ConfirmState loadMergeRequireConfirm(Command *command) {
    printMessage(YELLOW, "Do you really want to load merge rule[Yes|No]??");
    return REQUIRED;
}

ConfirmState saveMergeRequireConfirm(Command *command) {
    printMessage(YELLOW, "Do you really want to save merge rule[Yes|No]??");
    return REQUIRED;
}

ConfirmState quitRequireConfirm(Command *command) {
    printMessage(YELLOW, "Do you really want to quit[Yes|No]??");
    return REQUIRED;
}