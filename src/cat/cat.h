#ifndef CAT_H
#define CAT_H

#include <stdbool.h>
#include <stdio.h>

#define LAST_SPECIAL_SYMBOL 31
#define DEL_ASCII 127
#define SPECIAL_SYMBOL_OFFSET 64

typedef struct {
  bool b;
  bool e;
  bool n;
  bool s;
  bool t;
  bool v;
} Options;

void printHelp();
void printInvalidOption();
int setFlags(char flag, Options* opt);
int flagInit(int argc, char** argv, Options* opt);

void printFiles(int filesCount, char** filesPath, const Options* opt);
void printFile(FILE* file, const Options* opt);
void processSymbol(char symbol, const Options* const opt);
void printCtrlSymbol(char symbol);

void optionsInit(Options* opt);
void runCat(int argc, char** argv);

#endif
