#include <stdio.h>
#include <stdlib.h>
#include <memory.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../logger/logger.h"
#include "../exception/exception.h"
#include "../datatype/datatype.h"
#include "../datatype/stringtype.h"
#include "../datastruct/hashmap.h"
#include "../printer/printer.h"

#include "command.h"
#include "executor.h"

#define INITIAL_COMMAND_COUNT           10
#define COMMAND_BUFFER_SIZE             2048
#define COMMAND_NAME_BUFFER_SIZE        100
#define COMMAND_PARAM_BUFFER_SIZE       100

#define CONFIRM_STATE_UNKNOWN           0
#define CONFIRM_STATE_YES               1
#define CONFIRM_STATE_NO                2

#define CONFIRM_STRING_YES              "Yes"
#define CONFIRM_STRING_NO               "No"

#define LOAD_CONFIG_NAME                "loadConfig"
#define LOAD_MODEL_NAME                 "loadModel"
#define SAVE_MODEL_NAME                 "saveModel"
#define SHOW_MODEL_NAME                 "showModel"
#define TRAIN_VOCAB_NAME                "trainVocabulary"
#define LOAD_VOCAB_NAME                 "loadVocabulary"
#define SAVE_VOCAB_NAME                 "saveVocabulary"
#define LOAD_MERGE_NAME                 "loadMergeRule"
#define SAVE_MERGE_NAME                 "saveMergeRule"
#define INPUT_TEXT_NAME                 "inputText"
#define SHOW_HELP_NAME                  "showHelp"
#define QUIT_NAME                       "quit"

#define LOAD_CONFIG_DESC                "loadConfig"
#define LOAD_MODEL_DESC                 "loadModel"
#define SAVE_MODEL_DESC                 "saveModel"
#define SHOW_MODEL_DESC                 "showModel"
#define TRAIN_VOCAB_DESC                "trainVocabulary"
#define LOAD_VOCAB_DESC                 "loadVocabulary"
#define SAVE_VOCAB_DESC                 "saveVocabulary"
#define LOAD_MERGE_DESC                 "loadMergeRule"
#define SAVE_MERGE_DESC                 "saveMergeRule"
#define INPUT_TEXT_DESC                 "inputText"
#define SHOW_HELP_DESC                  "showHelp"
#define QUIT_DESC                       "quit"

typedef struct Configuration Configuration;

struct Configuration {

    String *name;

    String *description;

    bool requireParameter;

    Executor executor;

    RequireConfirm requireConfirm;
};

struct Command {

    String *name;

    String *parameter;

    Executor execute;

    RequireConfirm requireConfirm;
};

extern Logger logger;

static Map *commandConfigMap;

static char commandBuffer[COMMAND_BUFFER_SIZE];

static void resetDataBuffer(char *databuffer, int size);

static bool isCommandBlank(char *commandLine);

static Command* parseCommand(char *commandLine);

static ConfirmState defaultRequireConfirm(Command *command);

static bool parseCommandElement(char *commandLine, char *commandElement);

static Command *buildCommand(String *name, String *parameter, Executor executor, RequireConfirm requireConfirm);

static Configuration* buildConfiguration(String *name, String *description, 
                                         bool requireParameter, Executor executor, RequireConfirm requireConfirm);

void initCommandConfig() {
    commandConfigMap = createHashMap(StringHashCode, StringEqualFun, INITIAL_COMMAND_COUNT);

    String *loadConfigName = createString(LOAD_CONFIG_NAME);
    String *loadConfigDesc = createString(LOAD_CONFIG_DESC);
    Configuration *loadConfigDeepConfiguration = buildConfiguration(loadConfigName, loadConfigDesc, true, loadConfigExecutor, loadConfigRequireConfirm);
    commandConfigMap->put(commandConfigMap, loadConfigName, loadConfigDeepConfiguration);

    String *loadModelName = createString(LOAD_MODEL_NAME);
    String *loadModelDesc = createString(LOAD_MODEL_DESC);
    Configuration *loadModelConfiguration = buildConfiguration(loadModelName, loadModelDesc, true, loadModelExecutor, loadModelRequireConfirm);
    commandConfigMap->put(commandConfigMap, loadModelName, loadModelConfiguration);

    String *saveModelName = createString(SAVE_MODEL_NAME);
    String *saveModelDesc = createString(SAVE_MODEL_DESC);
    Configuration *saveModelConfiguration = buildConfiguration(saveModelName, saveModelDesc, true, saveModelExecutor, saveModelRequireConfirm);
    commandConfigMap->put(commandConfigMap, saveModelName, saveModelConfiguration);

    String *showModelName = createString(SHOW_MODEL_NAME);
    String *showModelDesc = createString(SHOW_MODEL_DESC);
    Configuration *showModelConfiguration = buildConfiguration(showModelName, showModelDesc, false, showModelExecutor, defaultRequireConfirm);
    commandConfigMap->put(commandConfigMap, showModelName, showModelConfiguration);

    String *trainVocabName = createString(TRAIN_VOCAB_NAME);
    String *trainVocabDesc = createString(TRAIN_VOCAB_DESC);
    Configuration *trainVocabConfiguration = buildConfiguration(trainVocabName, trainVocabDesc, true, trainVocabExecutor, trainVocabRequireConfirm);
    commandConfigMap->put(commandConfigMap, trainVocabName, trainVocabConfiguration);

    String *loadVocabName = createString(LOAD_VOCAB_NAME);
    String *loadVocabDesc = createString(LOAD_VOCAB_DESC);
    Configuration *loadVocabConfiguration = buildConfiguration(loadVocabName, loadVocabDesc, true, loadVocabExecutor, loadVocabRequireConfirm);
    commandConfigMap->put(commandConfigMap, loadVocabName, loadVocabConfiguration);

    String *saveVocabName = createString(SAVE_VOCAB_NAME);
    String *saveVocabDesc = createString(SAVE_VOCAB_DESC);
    Configuration *saveVocabConfiguration = buildConfiguration(saveVocabName, saveVocabDesc, true, saveVocabExecutor, saveVocabRequireConfirm);
    commandConfigMap->put(commandConfigMap, saveVocabName, saveVocabConfiguration);

    String *loadMergeName = createString(LOAD_MERGE_NAME);
    String *loadMergeDesc = createString(LOAD_MERGE_DESC);
    Configuration *loadMergeConfiguration = buildConfiguration(loadMergeName, loadMergeDesc, true, loadMergeExecutor, loadMergeRequireConfirm);
    commandConfigMap->put(commandConfigMap, loadMergeName, loadMergeConfiguration);

    String *saveMergeName = createString(SAVE_MERGE_NAME);
    String *saveMergeDesc = createString(SAVE_MERGE_DESC);
    Configuration *saveMergeConfiguration = buildConfiguration(saveMergeName, saveMergeDesc, true, saveMergeExecutor, saveMergeRequireConfirm);
    commandConfigMap->put(commandConfigMap, saveMergeName, saveMergeConfiguration);

    String *showHelpName = createString(SHOW_HELP_NAME);
    String *showHelpDesc = createString(SHOW_HELP_DESC);
    Configuration *showHelpConfiguration = buildConfiguration(showHelpName, showHelpDesc, false, showHelpExecutor, defaultRequireConfirm);
    commandConfigMap->put(commandConfigMap, showHelpName, showHelpConfiguration);

    String *inputTextName = createString(INPUT_TEXT_NAME);
    String *inputTextDesc = createString(INPUT_TEXT_DESC);
    Configuration *inputTextConfiguration = buildConfiguration(inputTextName, inputTextDesc, true, inputTextExecutor, defaultRequireConfirm);
    commandConfigMap->put(commandConfigMap, inputTextName, inputTextConfiguration);

    String *quitName = createString(QUIT_NAME);
    String *quitDesc = createString(QUIT_DESC);
    Configuration *quitConfiguration = buildConfiguration(quitName, quitDesc, false, quitExecutor, quitRequireConfirm);
    commandConfigMap->put(commandConfigMap, quitName, quitConfiguration);
}

static Command* parseCommand(char *commandLine) {
    int charIndex = 0;
    int commandIndex = 0;
    int length = strlen(commandLine);
    char commandBuffer[COMMAND_BUFFER_SIZE];
    String *commandParts[2] = {NULL, NULL};
    bool limitRange = false;
    for (int i=0;i<length;++i) {
        char character = commandLine[i];
        if (character == '[') {
            limitRange = true;
            charIndex = 0;
        } else if (character == ']') {
            if (limitRange == true) {
                limitRange = false;
                commandParts[commandIndex] = createStringWithRange(commandBuffer, 0, charIndex);
                charIndex = 0;
                commandIndex++;
            }
        } else {
            if (limitRange == true) {
                commandBuffer[charIndex] = character;
                charIndex++;
            } else {
                if (character != ' ') {
                    commandBuffer[charIndex] = character;
                    charIndex++;
                } else {
                    commandParts[commandIndex] = createStringWithRange(commandBuffer, 0, charIndex);
                    charIndex = 0;
                    commandIndex++;
                }

                if (i==length-1) {
                    commandParts[commandIndex] = createStringWithRange(commandBuffer, 0, charIndex);
                    charIndex = 0;
                    commandIndex++;
                }
            }
        }
    }

    String *name = commandParts[0];
    if (commandConfigMap->containsKey(commandConfigMap, name)) {
        Configuration *configuration = commandConfigMap->get(commandConfigMap, name);
        if (configuration->requireParameter) {
            String *parameter = commandParts[1];
            if (parameter == NULL) {
                printMessage(RED, "Command parameter is blank[%s]^o^", name->getValue(name));
                return NULL;
            } else {
                return buildCommand(name, parameter, configuration->executor, configuration->requireConfirm);
            }
        } else {
            return buildCommand(name, NULL, configuration->executor, configuration->requireConfirm);
        }
    } else {
        printMessage(RED, "Command is not supported[%s]^o^", name->getValue(name));
        return NULL;
    }
}

static int parseConfirmState(char *commandLine) {
    if (strcasecmp(commandLine, CONFIRM_STRING_YES) == 0) {
        return CONFIRM_STATE_YES;
    } else if (strcasecmp(commandLine, CONFIRM_STRING_NO) == 0) {
        return CONFIRM_STATE_NO;
    } else {
        return CONFIRM_STATE_UNKNOWN;
    }
}

static Configuration* buildConfiguration(String *name, String *description, 
                                         bool requireParameter, Executor executor, RequireConfirm requireConfirm) {
    Configuration *configuration = (Configuration *)allocate(sizeof(Configuration));
    if (configuration != NULL) {
        configuration->name = name;
        configuration->description = description;
        configuration->requireParameter = requireParameter;
        configuration->requireConfirm = requireConfirm;
        configuration->executor = executor;
    }
    return configuration;
}

static Command *buildCommand(String *name, String *parameter, Executor executor, RequireConfirm requireConfirm) {
    Command *command = (Command *)allocate(sizeof(Command));
    if (command != NULL) {
        command->name = name;
        command->parameter = parameter;
        command->requireConfirm = requireConfirm;
        command->execute = executor;
        
        return command;
    }
    return NULL;
}

static void releaseCommand(Command *command) {
    if (command != NULL) {
        releaseString(command->name);
        releaseString(command->parameter);
        release(command);
    }
}

void runCommandEvent() {
    Command *currentCommand = NULL;
    bool commandRequireConfirm = false;
    while(true) {
        if (!commandRequireConfirm) {
            printMessage(GREEN, "\nPlease enter command here^+^");
        }
        resetDataBuffer(commandBuffer, COMMAND_BUFFER_SIZE);
        fgets(commandBuffer, COMMAND_BUFFER_SIZE, stdin);
        commandBuffer[strcspn(commandBuffer, "\n")] = 0;
        if (commandRequireConfirm) {
            int state = parseConfirmState(commandBuffer);
            if (state == CONFIRM_STATE_UNKNOWN) {
                printMessage(YELLOW, "Please enter confirm decision[Yes|No]!");
                continue;
            }

            if (state == CONFIRM_STATE_YES) {
                currentCommand->execute(currentCommand);
                releaseCommand(currentCommand);
                commandRequireConfirm = false;
                currentCommand = NULL;
                
            }
            
            if (state == CONFIRM_STATE_NO) {
                releaseCommand(currentCommand);
                commandRequireConfirm = false;
                currentCommand = NULL;
            }
        } else {
            currentCommand = parseCommand(commandBuffer);
            if (currentCommand != NULL) {
                ConfirmState confirmState = currentCommand->requireConfirm(currentCommand);
                if (confirmState == REQUIRED) {
                    commandRequireConfirm = true;
                } else if (confirmState == UNREQUIRED) {
                    currentCommand->execute(currentCommand);
                    releaseCommand(currentCommand);
                    currentCommand = NULL;
                } else if (confirmState == EXCEPTION) {
                    continue;
                }
            }
        }
    }
}

String* getCommandName(Command *this) {
    if (this != NULL) {
        return this->name;
    }
    return NULL;
}

String* getCommandParam(Command *this) {
    if (this != NULL) {
        return this->parameter;
    }
    return NULL;
}

void showNetworkInfo() {
    printMessage(YELLOW, "\n");
    printMessage(YELLOW, "   ****   **   **  ****  **     *****     ********  *****         *       **   **   ****   *******   *****   *****    **   **  *****  *****   ");
    printMessage(YELLOW, "  **  **  *******   **   **     **        ********  **   **      ***      ***  **  **  **  *******  **   **  **   **  *******  **     **   ** ");
    printMessage(YELLOW, "  ***     ** * **   **   **     ****         **     **   **     ** **     **** **  ***     **       **   **  **   **  ** * **  ****   **   **  ");
    printMessage(YELLOW, "     ***  **   **   **   **     ****         **     *****      **   **    ** ****     ***  *****    **   **  *****    **   **  ****   *****   ");
    printMessage(YELLOW, "  **  **  **   **   **   *****  **           **     ** **     *********   **  ***  **  **  *****    **   **  ** **    **   **  **     ** **   ");
    printMessage(YELLOW, "   ****   **   **  ****  *****  *****        **     **  ***  ***     ***  **   **   ****   **        *****   **  ***  **   **  *****  **  *** ");
    printMessage(YELLOW, "\n");
    
    printMessage(WHITE, "+---------------------------------------------------------------------------------------------------------------------------------------------+");
    printMessage(WHITE, "+ SmileTransformer is deep and convolutional neural network implementation with C language. It implemnets the MLP architecture and could be   +");
    printMessage(WHITE, "+ configured as both multi-layer perceptron neural network or convolution neural network for image recognition usage. Please refer to the     +");
    printMessage(WHITE, "+ link for more detail: https://github.com/shaojianqing/SmileNetwork [Enter showHelp for command help information^+^]                         +");
    printMessage(WHITE, "+---------------------------------------------------------------------------------------------------------------------------------------------+");
}

void showCommandInfo() {
    printMessage(WHITE, "+-------------------+-------------------------------------------------------------------------------------------------------------------------+");
    printMessage(WHITE, "+ Command           + Description                                                                                                             +");
    printMessage(WHITE, "+-------------------+-------------------------------------------------------------------------------------------------------------------------+");
    printMessage(WHITE, "+ loadConfig        + load model configuration file from config path parameter. It is used to initialize model.                               +");
    printMessage(WHITE, "+-------------------+-------------------------------------------------------------------------------------------------------------------------+");
    printMessage(WHITE, "+ loadModel         + load model data file from mdoel path parameter. It is used to load model saved before.                                  +");
    printMessage(WHITE, "+-------------------+-------------------------------------------------------------------------------------------------------------------------+");
    printMessage(WHITE, "+ saveModel         + save model data to mdoel file with path parameter. It is used to save model after trained.                              +");
    printMessage(WHITE, "+-------------------+-------------------------------------------------------------------------------------------------------------------------+");
    printMessage(WHITE, "+ trainVocabulary   + start training vocabulary with  filepath parameter. It is used to start the vocabulary training process.                +");
    printMessage(WHITE, "+-------------------+-------------------------------------------------------------------------------------------------------------------------+");
    printMessage(WHITE, "+ saveVocabulary    + save vocabulary training result to file with path parameter. It is used only after vocabulary trained.                  +");
    printMessage(WHITE, "+-------------------+-------------------------------------------------------------------------------------------------------------------------+");
    printMessage(WHITE, "+ saveMergeRule     + save merge rule training result to file with path parameter. It is used only after vocabulary trained.                  +");
    printMessage(WHITE, "+-------------------+-------------------------------------------------------------------------------------------------------------------------+");
    printMessage(WHITE, "+ showModel         + show model structure with layer and dimension. It is used to show model configurations.                                 +");
    printMessage(WHITE, "+-------------------+-------------------------------------------------------------------------------------------------------------------------+");
    printMessage(WHITE, "+ showHelp          + show command help information list just as above content.                                                               +");
    printMessage(WHITE, "+-------------------+-------------------------------------------------------------------------------------------------------------------------+");
    printMessage(WHITE, "+ quit              + quit running process without saving model data to model file anyway.                                                    +");
    printMessage(WHITE, "+-------------------+-------------------------------------------------------------------------------------------------------------------------+");
}

static bool parseCommandElement(char *commandLine, char *commandElement) {
    int i = 0, j = 0;
    bool parsed = false;
    while (commandLine[i] != '\0') {
        if (commandLine[i] == ' ') {
            if (parsed) {
                j++;
                commandElement[j] = '\0';
                return true;
                break;
            } else {
                i++;
            }
        } else {
            commandElement[j] = commandLine[i];
            commandLine[i] = ' ';
            parsed = true;
            i++;
            j++;
        }
    }
    commandElement[j] = '\0';
    return parsed;
}

static bool isCommandBlank(char *commandLine) {
    if (commandLine == NULL) {
        return true;
    }

    int i = 0;
    while(commandLine[i] != '\0') {
        if (commandLine[i] != ' ' && commandLine[i] != '\n' && commandLine[i] != '\r') {
            return false;
        }
        i++;
    }
    return true;
}

static ConfirmState defaultRequireConfirm(Command *command) {
    return UNREQUIRED;
}

static void resetDataBuffer(char *databuffer, int size) {
    for (int i=0;i<size;++i) {
        databuffer[i] = '\0';
    }
}