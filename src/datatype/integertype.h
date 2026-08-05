typedef struct Integer Integer;

struct Integer {

    int (*getValue)(Integer *this);

    void (*setValue)(Integer *this, int value);
};

Integer* createInteger(int value);

void releaseInteger(Integer *integer);

int IntegerHashCode(Object *integer);

bool IntegerEqualFun(Object *integer1, Object *intege2);

int IntegerCompareFun(Object *integer1, Object *intege2); 