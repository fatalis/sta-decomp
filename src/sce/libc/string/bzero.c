#include <string.h>

void bzero(void *b, size_t length) {
    char *ptr = (char *)b;

    while (length--) {
        *ptr++ = 0;
    }
}
