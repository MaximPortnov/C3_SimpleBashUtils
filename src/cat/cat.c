#include "cat.h"

#include <ctype.h>
#include <getopt.h>
#include <stdlib.h>

const char shortFlags[] = "AbeEnstTv";
const struct option longFlags[] = {{"show-all", no_argument, NULL, 'A'},
                                   {"number-nonblank", no_argument, NULL, 'b'},
                                   {"show-ends", no_argument, NULL, 'E'},
                                   {"number", no_argument, NULL, 'n'},
                                   {"squeeze-blank", no_argument, NULL, 's'},
                                   {"show-tabs", no_argument, NULL, 'T'},
                                   {"show-nonprinting", no_argument, NULL, 'v'},
                                   {"help", no_argument, NULL, 0}};

int setFlags(char flag, Options* opt) {
  int res = 0;
  switch (flag) {
    case 'A':
      opt->v = true;
      opt->e = true;
      opt->t = true;
      break;
    case 'b':
      opt->b = true;
      break;
    case 'e':
      opt->v = true;
      opt->e = true;
      break;
    case 'E':
      opt->e = true;
      break;
    case 'n':
      opt->n = true;
      break;
    case 's':
      opt->s = true;
      break;
    case 't':
      opt->v = true;
      opt->t = true;
      break;
    case 'T':
      opt->t = true;
      break;
    case 'v':
      opt->v = true;
      break;
    case 0:
      printHelp();
      break;
    case '?':
      printInvalidOption();
      res = 1;
      break;
    default:
      printInvalidOption();
      res = 1;
      break;
  }
  return res;
}

void printInvalidOption() {
  fprintf(stderr, "Try './s21_cat --help' for more information.\n");
}

void printHelp() {
  printf("Usage: ./s21_cat [OPTION]... [FILE]...\n");
  printf("Concatenate FILE(s) to standard output.\n");
  printf("\n");
  printf("With no FILE, or when FILE is -, read standard input.\n");
  printf("\n");
  printf("  -A, --show-all           equivalent to -vET\n");
  printf(
      "  -b, --number-nonblank    number nonempty output lines, overrides "
      "-n\n");
  printf("  -e                       equivalent to -vE\n");
  printf("  -E, --show-ends          display $ at end of each line\n");
  printf("  -n, --number             number all output lines\n");
  printf("  -s, --squeeze-blank      suppress repeated empty output lines\n");
  printf("  -t                       equivalent to -vT\n");
  printf("  -T, --show-tabs          display TAB characters as ^I\n");
  printf(
      "  -v, --show-nonprinting   use ^ and M- notation, except for LFD and "
      "TAB\n");
  printf("      --help         display this help and exit\n");
  printf("\n");
  printf("Examples:\n");
  printf(
      "  ./s21_cat f - g  Output f's contents, then standard input, then g's "
      "contents.\n");
  printf("  ./s21_cat        Copy standard input to standard output.\n");
}
int flagInit(int argc, char** argv, Options* opt) {
  char flag;
  int long_option_index = 0;
  int res = 0;
  while (!res && ((flag = getopt_long(argc, argv, shortFlags, longFlags,
                                      &long_option_index)) != -1)) {
    if (setFlags(flag, opt)) {
      res = 1;
    }
  }
  if (opt->b) {
    opt->n = false;
  }
  return res;
}

void printFiles(int filesCount, char** filesPath, const Options* opt) {
  FILE* current_file = NULL;
  char* fileName = NULL;
  for (int i = filesCount; i > 0; --i) {
    fileName = *(filesPath + filesCount - i);
    current_file = fopen(fileName, "r");
    if (current_file == NULL) {
      fprintf(stderr, "s21_cat: %s: No such file or directory\n", fileName);
      continue;
    }
    printFile(current_file, opt);
    fclose(current_file);
  }
}

void printFile(FILE* file, const Options* opt) {
  char symbol = fgetc(file);
  static char preSymbol = '\n';
  static long unsigned int linesCount = 0;
  static int countN = 1;
  while (!feof(file)) {
    if (symbol == '\n') {
      ++countN;
    } else {
      countN = 0;
    }
    if (opt->s && countN > 2) {
      preSymbol = symbol;
      symbol = fgetc(file);
      continue;
    }
    if (opt->e && symbol != '\n' && preSymbol == '\r' && !opt->v) {
      printf("\r");
    }
    if (opt->b && symbol != '\n' && preSymbol == '\n') {
      ++linesCount;
      printf("%6zu\t", linesCount);
    } else if (opt->n && preSymbol == '\n') {
      ++linesCount;
      printf("%6zu\t", linesCount);
    }
    if (opt->e && symbol == '\n') {
      if (!opt->v && preSymbol == '\r') {
        printCtrlSymbol(preSymbol);
      }
      printf("$");
    }
    processSymbol(symbol, opt);
    preSymbol = symbol;
    symbol = fgetc(file);
  }
}

void processSymbol(char symbol, const Options* const opt) {
  if (symbol == '\n') {
    fputc(symbol, stdout);
  } else if (symbol == '\t') {
    if (opt->t) {
      printCtrlSymbol(symbol);
    } else {
      printf("%c", symbol);
    }
  } else if (((unsigned char)symbol) > DEL_ASCII) {
    if (opt->v) {
      const char meta_symbol = (signed char)symbol + DEL_ASCII + 1;
      printf("M-");
      if (meta_symbol <= LAST_SPECIAL_SYMBOL || meta_symbol == DEL_ASCII) {
        printCtrlSymbol(meta_symbol);
      } else {
        fputc(meta_symbol, stdout);
      }

    } else {
      fputc(symbol, stdout);
    }
  } else if (opt->v && (symbol <= LAST_SPECIAL_SYMBOL || symbol == DEL_ASCII)) {
    printCtrlSymbol(symbol);
  } else {
    if (!(opt->e && symbol == '\r')) {
      fputc(symbol, stdout);
    }
  }
}

void printCtrlSymbol(char symbol) {
  if (symbol == DEL_ASCII) {
    printf("^%c", symbol - SPECIAL_SYMBOL_OFFSET);
  } else {
    printf("^%c", symbol + SPECIAL_SYMBOL_OFFSET);
  }
}

void optionsInit(Options* opt) {
  opt->b = false;
  opt->e = false;
  opt->n = false;
  opt->s = false;
  opt->t = false;
  opt->v = false;
}

void runCat(int argc, char** argv) {
  Options opt;
  optionsInit(&opt);
  if (!flagInit(argc, argv, &opt)) {
    printFiles(argc - optind, argv + optind, &opt);
  }
}