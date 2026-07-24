#include "embedding.h"

typedef struct EmbeddingTableImpl EmbeddingTableImpl;

struct EmbeddingTableImpl {

    EmbeddingTable base;

    byte *vectorBuffer;

    Vector **vectorTable;

    int vocabularySize;
};