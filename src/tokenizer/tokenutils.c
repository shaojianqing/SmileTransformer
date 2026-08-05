
#include "../common/common.h"
#include "../common/constant.h"

bool isSpace(char character) {
    return (character == ' ');
}

bool isCharacter(char character) {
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

bool isPunctuation(char character) {
    if (character == ',' || character == '.' || character == '!' || character == '?' || character == ':' || 
        character == ';' || character == '(' || character == ')' || character == '[' || character == ']' ||
        character == '{' || character == '}' || character == '"' || character == '<' || character == '>' ||
        character == '*' || character == '+' || character == '-' || character == '*' || character == '_' ||
        character == '%' || character == '@' || character == '=' || character == '|' || character == '#' || 
        character == '$' || character == '\\'|| character == '\'') {
        return true;
    }
    return false;
}