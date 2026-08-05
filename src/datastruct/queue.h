typedef struct Queue Queue;

struct Queue {

    int (*push)(Queue *this, Object *object);

    Object* (*poll)(Queue *this);

    bool (*adjust)(Queue *this, Object *object);

    bool (*isEmpty)(Queue *this);

    int (*getQueueCount)(Queue *this);
};

Queue *createIndexedPriorityQueue(CompareFunc comparator, 
                                  IndexGetter indexGetter, IndexSetter indexSetter, int initialCapacity);