typedef struct Queue Queue;
struct Queue {

    bool (*push)(Queue *this, Object *object);

    Object* (*offer)(Queue *this);

    int (*getQueueCount)(Queue *this);
};

Queue *createPriorityQueue(int initialCapacity, CompareFunc comparator);