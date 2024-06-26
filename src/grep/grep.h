#ifndef GREP_H
#define DREP_H

#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define LINE_BUFF 10
#define RED_COLOR              \
  if (isatty(STDOUT_FILENO)) { \
    printf("\033[1;31;40m");   \
  };
#define TURQUOISE_COLOR        \
  if (isatty(STDOUT_FILENO)) { \
    printf("\033[1;36;40m");   \
  };
#define GREEN_COLOR            \
  if (isatty(STDOUT_FILENO)) { \
    printf("\033[1;32;40m");   \
  };
#define PURPLE_COLOR           \
  if (isatty(STDOUT_FILENO)) { \
    printf("\033[1;35;40m");   \
  };
#define CLEAR_COLOR            \
  if (isatty(STDOUT_FILENO)) { \
    printf("\033[0m");         \
  };

typedef struct {
  bool e;
  bool i;
  bool v;
  bool c;
  bool l;
  bool n;
  bool h;
  bool s;
  bool f;
  bool o;
  char** patterns;
  regex_t* regexes;
  int* compilerRegex;
  size_t size;
} Options;

typedef struct {
  int* pos;
  int* len;
  size_t size;
} Matches;

typedef struct {
  const char* line;
  const int lineCount;
  const char* fileName;
  const int filesCount;
} LineFile;

int setFlag(char flag, Options* opt);
void printHelp();
void printInvalidOption();
int flagInit(int argc, char** argv, Options* opt);

void addPattFromStr(Options* opt, const char* const str);
int addPattFromFile(Options* opt, const char* const fileName);

char* readLineFromFile(FILE* file);

void processFile(int filesCount, char** filesPath, Options* opt);
void printFile(FILE* current_file, const char* fileName, const int filesCount,
               const Options* opt);
void printLine(const LineFile* lineFile, const Matches* matches,
               const Options* opt);

void printFileName(const char* fileName, const int filesCount,
                   const Options* opt);
void printLineCount(const int lineCount, const Options* opt);
void printLineWithFlagO(const LineFile* lineFile, const Matches* matches,
                        const Options* opt);

int findMatches(regex_t* reg, const int compilerRegex, const char* str,
                Matches* matches);
void processMatches(Matches* dct, const Matches* src);
bool symbolIsMatches(size_t index, const Matches* matches);

void matchesInit(Matches* matches);
void matchesFree(Matches* matches);
void matchesAdd(Matches* matches, int pos, int len);
void matchesAddMatches(Matches* dst, Matches* src);
void matchesUpdate(Matches* matches, size_t index, int newPos, int newLen);
void swap(int* a, int* b);
void matchesSort(Matches* matches);
bool matchesIsEmpty(Matches* matches);

void optionInit(Options* opt);
void optionFree(Options* opt);
int optionCompileRegexes(Options* opt);
void runGrep(int argc, char** argv);

#endif