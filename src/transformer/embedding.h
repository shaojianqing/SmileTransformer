typedef struct EmbeddingTable EmbeddingTable;

struct EmbeddingTable {

    Vector* (*lookup)(int index);
};

