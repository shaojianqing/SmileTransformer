#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

#include "../printer/printer.h"

#include "logger.h"

#define LOG_BUFFER_SIZE     256

#define LOG_FILE_NAME      "LOG_FILE_NAME"

#define DEBUG_LEVEL        1 
#define INFO_LEVEL         2 
#define WARN_LEVEL         3 
#define ERROR_LEVEL        4 
#define FATAL_LEVEL        5 

#define DEBUG_TITLE        "[DEBUG]"
#define INFO_TITLE         "[INFO]"
#define WARN_TITLE         "[WARN]"
#define ERROR_TITLE        "[ERROR]"
#define FATAL_TITLE        "[FATAL]"

static int logLevel = INFO_LEVEL;

static void debug(const char *format, ...);

static void info(const char *format, ...);

static void warn(const char *format, ...);

static void error(const char *format, ...);

static void fatal(const char *format, ...);

static void log(const char *level, const char *message);

Logger logger;

static FILE *logFile = NULL;

void initLoggerConfig() {

    char *logFilename = getenv(LOG_FILE_NAME);
    if (logFilename == NULL) {
        printMessage(RED, "log filename has not been set, please set it via environment variable^+^");
        exit(EXIT_FAILURE);
    }

    logFile = fopen(logFilename, "a");
    
    logger.debug = debug;
    logger.info = info;
    logger.warn = warn;
    logger.error = error;
    logger.fatal = fatal;
}

static void debug(const char *format, ...) {
    char buffer[LOG_BUFFER_SIZE];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

    if (logLevel <= DEBUG_LEVEL) {
         log(DEBUG_TITLE, buffer);
    }
}

static void info(const char *format, ...) {
    char buffer[LOG_BUFFER_SIZE];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

    if (logLevel <= INFO_LEVEL) {
        log(INFO_TITLE, buffer);
    }
}

static void warn(const char *format, ...) {
    char buffer[LOG_BUFFER_SIZE];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

    if (logLevel <= WARN_LEVEL) {
        log(WARN_TITLE, buffer);
    }
}

static void error(const char *format, ...) {
    char buffer[LOG_BUFFER_SIZE];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

    if (logLevel <= ERROR_LEVEL) {
        log(ERROR_TITLE, buffer);
    }
}

static void fatal(const char *format, ...) {
    char buffer[LOG_BUFFER_SIZE];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

    if (logLevel <= FATAL_LEVEL) {
        log(FATAL_TITLE, buffer);
    }
}

static void log(const char *level, const char *message) {
    long now = time(NULL);
	char dateBuffer[32];
	strftime(dateBuffer, sizeof(dateBuffer), "%Y-%m-%d %H:%M:%S", localtime(&now));

    fprintf(logFile, "%s %s %s\n", dateBuffer, level, message);
    fflush(logFile);
}