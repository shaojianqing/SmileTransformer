
typedef enum ParseState ParseState;

enum ParseState {
    NONE = 0,
    WORD = 1,
    SPACE_PREFIX = 2,
    PUNCTUATION = 3,
};

bool isSpace(char character);

bool isCharacter(char character);

bool isPunctuation(char character);