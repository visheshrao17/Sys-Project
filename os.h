#ifndef OS_H
#define OS_H

#include <stddef.h>

// --- Memory Module ---
void Memory_init(void);
int Memory_peek(int address);
void Memory_poke(int address, int value);
int Memory_alloc(int size);
void Memory_deAlloc(int objectAddress);

// --- Math Module ---
void Math_init(void);
int Math_add(int x, int y);
int Math_subtract(int x, int y);
int Math_multiply(int x, int y);
int Math_divide(int x, int y);
int Math_mod(int x, int y);
int Math_power(int base, int exponent);

// --- String Module ---
typedef struct {
    int maxLen;
    int length;
    char *chars;
} String;

void String_init(void);
String* String_new(int maxLength);
void String_dispose(String* this);
void String_appendChar(String* this, char c);
int String_length(const String* this);
void String_toUpper(String* this);
void String_reverse(String* this);

// --- Sys Module ---
void Sys_init(void);
void Sys_halt(void);
void Sys_error(int errorCode);
void Sys_wait(int duration);

// --- Main Application ---
void Main_main(void);

#endif // OS_H
