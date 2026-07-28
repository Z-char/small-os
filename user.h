#pragma once
#include "common.h"

__attribute__((noreturn)) void exit(void);
void putchar(char ch);
long getchar(void);
int readfile(const char*, char*, int);
int writefile(const char*, const char*, int);

int syscall(int, int, int, int);
