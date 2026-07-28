typedef struct Queue Queue;
struct Queue {

    bool (*push)(Queue *this, Object *object);

    bool (*adjust)(Queue *this, Object *object, int queueIndex);

    Object* (*offer)(Queue *this);

    bool (*isEmpty)(Queue *this);

    int (*getQueueCount)(Queue *this);
};

Queue *createPriorityQueue(CompareFunc comparator, int initialCapacity);