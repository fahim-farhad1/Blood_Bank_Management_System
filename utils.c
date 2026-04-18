#include <stdio.h>
#include <string.h>
#include "utils.h"

void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void removeNewline(char str[]) {
    str[strcspn(str, "\n")] = '\0';
}

