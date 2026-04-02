#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "os.h"

void String_init(void) {
    printf("[OS] String module loaded.\n");
}

String* String_new(int maxLength) {
    if (maxLength <= 0) return NULL;
    String* s = (String*)malloc(sizeof(String));
    if (!s) return NULL;
    s->maxLen = maxLength;
    s->length = 0;
    s->chars = (char*)malloc(maxLength + 1);
    if (!s->chars) {
        free(s);
        return NULL;
    }
    s->chars[0] = '\0';
    return s;
}

void String_dispose(String* this) {
    if (!this) return;
    free(this->chars);
    free(this);
}

void String_appendChar(String* this, char c) {
    if (!this) return;
    if (this->length >= this->maxLen) return;
    this->chars[this->length++] = c;
    this->chars[this->length] = '\0';
}

int String_length(const String* this) {
    if (!this) return 0;
    return this->length;
}

void String_toUpper(String* this) {
    int i = 0;

    if (!this) return;
    for (i = 0; i < this->length; ++i) {
        this->chars[i] = (char)toupper((unsigned char)this->chars[i]);
    }
}

void String_reverse(String* this) {
    int left = 0;
    int right = 0;

    if (!this) return;

    right = this->length - 1;
    while (left < right) {
        char temp = this->chars[left];
        this->chars[left] = this->chars[right];
        this->chars[right] = temp;
        ++left;
        --right;
    }
}
