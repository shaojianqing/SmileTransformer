#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <string.h>
#include <stdarg.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"

#include "stringtype.h"

#define DEFALUT_STRING_SPACE		16
#define DEFAULT_BUFFER_SIZE     	2048

typedef struct StringImpl {

	String base;

	long length;

	char *value;

} StringImpl;

static void bindFunction(StringImpl *this);

static long getLength(String *this);

static char* getValue(String *this);

static String* subString(String *this, int start, int end);

static String* catString(String *this, String *string); 

String* createString(const char *value) {
	if (value == NULL) {
		return NULL;
	}

	long length = strlen(value);
	if (length == 0) {
		return NULL;
	}

	StringImpl *impl = (StringImpl *)malloc(sizeof(StringImpl));
	if (impl == NULL) {
		return NULL;
	}

	bindFunction(impl);
	impl->length = length;
	impl->value = malloc(length + 1);
	memcpy(impl->value, value, length);
	impl->value[length] = '\0';

	return (String*)impl;
}

String* createStringWithFormat(const char *format, ...) {
	char buffer[DEFAULT_BUFFER_SIZE];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

	return createString(buffer);
}

String* createStringWithRange(const char *value, int startIndex, int endIndex) {
	char buffer[DEFAULT_BUFFER_SIZE];
	int limit = endIndex - startIndex;
	for (int i=0;i<limit;++i) {
		buffer[i] = value[i + startIndex];
	}
	buffer[limit] = '\0';
	return createString(buffer);
}

void releaseString(String* string) {
	if (string != NULL) {
		StringImpl *impl = (StringImpl*)string;
		if (impl->value != NULL) {
			release(impl->value);
		}
		release(impl);
	}
}

static void bindFunction(StringImpl *impl) {
	if (impl != NULL) {
		impl->base.getLength = getLength;
		impl->base.getValue = getValue;
		impl->base.subString = subString;
		impl->base.catString = catString;	
	}
}

static long getLength(String *this) {
	if (this != NULL) {
		StringImpl *impl = (StringImpl*)this;
		return impl->length;
	} else {
		return 0;	
	}
}

static char* getValue(String *this) {
	if (this != NULL) {
		StringImpl *impl = (StringImpl*)this;
		return impl->value;
	} else {
		return NULL;	
	}
}

static String* subString(String *this, int startIndex, int endIndex) {
	if (this == NULL) {
		return NULL;
	}

	StringImpl *thisImpl = (StringImpl*)this;
	if (startIndex >= 0 && startIndex <= endIndex && endIndex < thisImpl->length) {
		StringImpl *impl = (StringImpl *)malloc(sizeof(StringImpl));
		if (impl != NULL) {
			bindFunction(impl);

			int length = endIndex - startIndex;
			char *value = malloc(length + 1);
			memcpy(value, thisImpl->value + startIndex, length);
			value[length] = '\0';

			impl->value = value;
			impl->length = length;
			return (String*)impl;
		}
	}
	return NULL;
}

static String* catString(String *this, String *string) {
	if (this != NULL) {
		StringImpl *thisImpl = (StringImpl *)this;
		StringImpl *stringImpl = (StringImpl *)string;
		if (stringImpl != NULL && stringImpl->length > 0) {
			StringImpl *newImpl = (StringImpl *)malloc(sizeof(StringImpl));
			if (newImpl != NULL) {
				bindFunction(newImpl);

                long totalLength = thisImpl->length + stringImpl->length;
				char *newValue = malloc(totalLength + 1);
				memcpy(newValue, thisImpl->value, thisImpl->length);
				memcpy(newValue + stringImpl->length, stringImpl->value, stringImpl->length);
				newValue[totalLength] = '\0';

				newImpl->value = newValue;
				newImpl->length = totalLength;
				return (String*)newImpl;
			}
		}
	}
	return NULL;
}

int StringHashCode(Object *object) {
	String *string = (String*)object;
	char *value = string->getValue(string);
	if (value != NULL && *value != '\0') {
		int hashCode = 0;
		while (*value!='\0') {
			hashCode = hashCode*31 + (*value);
			value++;
		}	
		return hashCode;
	} else {
		return 0;	
	}
}

bool StringEqualFun(Object *object1, Object *object2) {
	String *string1 = (String*)object1;
	String *string2 = (String*)object2;
	if (string1 != NULL && string2 != NULL) {
		if (string1 == string2) {
			return true;		
		} else {
			char *str1 = string1->getValue(string1);
			char *str2 = string2->getValue(string2);
			return (strcmp(str1, str2)==0);
		}
	} else if (string1 == NULL && string2 == NULL) {
		return true;
	} else {
		return false;	
	}
}
