
typedef struct List List;

struct List {

	bool (*add)(List *this, Object *object);

	bool (*addAll)(List *this, List *list);

	Object* (*get)(List *this, int index);

	bool (*remove)(List *this, Object *object);
	
	bool (*contain)(List *this, Object *object);

	int (*getSize)(List *this);
};

List *createArrayList(EqualFunc equalFunc, int capacity);

void releaseArrayList(List *this);

