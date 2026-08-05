#include <stdlib.h>
#include <memory.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"
#include "../datatype/datatype.h"

#include "arraylist.h"

typedef struct ArrayList {

	List base;
	
	Object **dataList;

	int capacity;

	int size;

	EqualFunc equal;

} ArrayList;

static int getSize(List *this);

static bool add(List *this, Object *object);

static bool addAll(List *this, List *list);

static Object* get(List *this, int index);

static bool remove(List *this, Object *object);

static bool contain(List *this, Object *object);

static bool expandArrayList(ArrayList *this);

static bool addInner(ArrayList *this, Object *object);

static Exception ValidationException = {ValidationExceptionType};

List *createArrayList(EqualFunc equal, int capacity) {
	if (equal != NULL && capacity > 0) {
		ArrayList *arrayList = (ArrayList *)malloc(sizeof(ArrayList));
		arrayList->base.add = add;
		arrayList->base.get = get;
		arrayList->base.addAll = addAll;
		arrayList->base.remove = remove;
		arrayList->base.getSize = getSize;
		arrayList->base.contain = contain;

		arrayList->dataList = malloc(sizeof(Object *)*capacity);
		memset(arrayList->dataList, 0, sizeof(Object *)*capacity);
		arrayList->equal = equal;
		arrayList->capacity = capacity;
		arrayList->size = 0;

		return (List *)arrayList;
	} else {
		throw(&ValidationException, "equal function is null for array list creation.");
	}
	return NULL;
}

void releaseArrayList(List *this) {
	if (this != NULL) {
		ArrayList *arrayList = (ArrayList *)this;
		free(arrayList->dataList);
		free(this);
	}
}

static int getSize(List *this) {
	if (this != NULL) {
		ArrayList *arrayList = (ArrayList *)this;
		return arrayList->size;	
	}
	return 0;
}

static bool add(List *this, Object *object) {
	if (this != NULL && object != NULL) {
		ArrayList *arrayList = (ArrayList *)this;
		if (arrayList->size >= arrayList->capacity) {
			expandArrayList(arrayList);
		}
		addInner(arrayList, object);
		return true;
	}
	return false;
}

static bool addAll(List *this, List *list) {
	if (list == NULL) {
		return false;
	}

	if (this != NULL) {
		int count = list->getSize(list);
		for (int i=0;i<count;++i) {
			Object *element = list->get(list, i);
			this->add(this, element);
		}
		return true;
	}
	return false;
}

static Object* get(List *this, int index) {
	if (this != NULL) {
		ArrayList *arrayList = (ArrayList *)this;
		if (index >= 0 && index < arrayList->size) {
			return arrayList->dataList[index];	
		}
	}
	return NULL;
}

static bool remove(List *this, Object *object) {
	if (this != NULL && object != NULL) {
		ArrayList *arrayList = (ArrayList*)this;
		int i=0, j=0;
		while (i<arrayList->size) {
			if (arrayList->equal(arrayList->dataList[i], object)) {
				break;
			}
			i++;		
		}
		j=i;
		while(j<arrayList->size-1) {
			arrayList->dataList[j]=arrayList->dataList[j+1];
			j++;		
		}	
		arrayList->dataList[arrayList->size-1] = NULL;
		arrayList->size--;
		return true;
	}
	return false;
}

static bool contain(List *this, Object *object) {
	if (this != NULL && object != NULL) {
		ArrayList *arrayList = (ArrayList*)this;
		for (int i=0;i<arrayList->size;++i) {
			if (arrayList->equal(arrayList->dataList[i], object)) {
				return true;
			}	
		}
	}
	return false;
}

static bool addInner(ArrayList *this, Object *object) {
	int index = this->size;
	this->dataList[index] = object;
	this->size++;
    return true;
}

static bool expandArrayList(ArrayList *this) {
	int newCapacity = this->capacity*2;
	Object **oldList = this->dataList;
	Object **newList = malloc(sizeof(Object *)*newCapacity);
	if (newList!=NULL) {
		memset(newList, 0, sizeof(Object *)*newCapacity);
		int i=0;
		for(i=0;i<this->size;++i) {
			newList[i] = oldList[i];		
		}	
		this->dataList = newList;
		this->capacity = newCapacity;
		free(oldList);
		return true;
	}
	return false;
}


