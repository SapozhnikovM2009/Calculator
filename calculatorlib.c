#include <stdio.h>
#include "calculatorlib.h"
#include "colors.h"
#include "assert.h"

const char *s = NULL;
int p = 0;

void SyntaxError(int p, char *err_mes) {
    fprintf(stderr, "Syntax error: wrong string, expected %s, got %c\n", err_mes, s[p]);
    fprintf(stderr, "%s\n", s);
    for (int i = 0; i < p; i++) {
        fprintf(stderr, " ");
    }
    fprintf(stderr, BOLD RED "^\n" BLACK);
}

int GetG(const char *str){
    
    s = str;
    p = 0;

    int val = GetE();
    if (s[p] != '$') {
        SyntaxError(p, "'$'");
        return ERROR_OUTPUT;
    }
    p++;
    return val;
}

int GetN() {
    int val = 0;
    int save_p = p;
    while ('0' <= s[p] && s[p] <= '9') {
        val = val * 10 + s[p] - '0';
        p++;
    }
    if (save_p == p) {
        SyntaxError(p, "['0'-'9']");
        return ERROR_OUTPUT;
    }
    return val;
}

int GetE() {
    int val = GetT();
    while (s[p] == '+' || s[p] == '-') {
        int op = s[p];
        p++;
        int val2 = GetT();
        if (op == '+') {
            val += val2;
        }
        else {
            val -= val2;
        }
    }
    return val;
}

int GetT() {
    int val = GetP();
    while (s[p] == '*' || s[p] == '/') {
        int op = s[p];
        int save_p = p;
        p++;
        int val2 = GetP();
        if (op == '*') {
            val *= val2;
        }
        else {
            if (val2 != 0) {
                val /= val2;
            }
            else {
                fprintf(stderr, "Can't /0\n");
                fprintf(stderr, "%s\n", s);
                for (int i = 0; i < save_p; i++) {
                    fprintf(stderr, " ");
                }
                fprintf(stderr, BOLD RED "^\n" BLACK);
                return ERROR_OUTPUT;
            }
        }
    }
    return val;
}

int GetP() {
    if (s[p] == '(') {
        p++;
        int val = GetE();
        assert(s[p] == ')');
        p++;
        return val;
    }
    else {
        return GetN();
    }
}
