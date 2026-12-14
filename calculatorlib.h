#ifndef CALCULATORLIB_H
#define CALCULATORLIB_H

enum {
    ERROR_OUTPUT = 0,
    NORMAL_OUTPUT = 1
};

int GetG(const char *str);
int GetN();
int GetP();
int GetT();
int GetE();

#endif