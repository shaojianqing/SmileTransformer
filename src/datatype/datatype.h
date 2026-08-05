
typedef int (*HashCode)(Object *key);

typedef bool (*EqualFunc)(Object *obj1, Object *obj2);

typedef int (*CompareFunc)(Object *obj1, Object *obj2);

typedef int (*IndexGetter)(Object *obj);

typedef void (*IndexSetter)(Object *obj, int index);