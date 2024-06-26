#include "grep.h"

#include <ctype.h>
#include <getopt.h>
#include <string.h>

const char shortFlags[] = "e:f:ivclnhso";
const struct option longFlags[] = {
    {"regexp", required_argument, NULL, 'e'},
    {"ignore-case", no_argument, NULL, 'i'},
    {"invert-match", no_argument, NULL, 'v'},
    {"count", no_argument, NULL, 'c'},
    {"files-with-matches", no_argument, NULL, 'l'},
    {"line-number", no_argument, NULL, 'n'},
    {"file", required_argument, NULL, 'f'},
    {"no-messages", no_argument, NULL, 's'},
    {"no-filename", no_argument, NULL, 'h'},
    {"only-matching", no_argument, NULL, 'o'},
    {"help", no_argument, NULL, 0},
    {NULL, 0, NULL, 0}};

int setFlag(char flag, Options* opt) {
  int res = 0;
  switch (flag) {
    case 'e':
      opt->e = true;
      addPattFromStr(opt, optarg);
      break;
    case 'f':
      opt->f = true;
      res = addPattFromFile(opt, optarg);
      break;
    case 'i':
      opt->i = true;
      break;
    case 's':
      opt->s = true;
      break;
    case 'v':
      opt->v = true;
      break;
    case 'n':
      opt->n = true;
      break;
    case 'h':
      opt->h = true;
      break;
    case 'o':
      opt->o = true;
      break;
    case 'l':
      opt->l = true;
      break;
    case 'c':
      opt->c = true;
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
void printHelp() {
  printf("Usage: ./s21_grep [OPTION]... PATTERNS [FILE]...\n");
  printf("Search for PATTERNS in each FILE.\n");
  printf("Example: ./s21_grep -i 'hello world' menu.h main.c\n");
  printf("PATTERNS can contain multiple patterns separated by newlines.\n\n");
  printf("Pattern selection and interpretation:\n");
  printf("  -e, --regexp=PATTERNS     use PATTERNS for matching\n");
  printf("  -f, --file=FILE           take PATTERNS from FILE\n");
  printf(
      "  -i, --ignore-case         ignore case distinctions in patterns and "
      "data\n");
  printf("Miscellaneous:\n");
  printf("  -s, --no-messages         suppress error messages\n");
  printf("  -v, --invert-match        select non-matching lines\n");
  printf("Output control:\n");
  printf("  -n, --line-number         print line number with output lines\n");
  printf(
      "  -h, --no-filename         suppress the file name prefix on output\n");
  printf(
      "  -o, --only-matching       show only nonempty parts of lines that "
      "match\n");
  printf(
      "  -c, --count               print only a count of selected lines per "
      "FILE\n");
  printf("  \n");
}
void printInvalidOption() {
  fprintf(
      stderr,
      "Usage: ./s21_grep [OPTION]... PATTERNS [FILE]...\nTry './grep --help' "
      "for more information.\n");
}

int flagInit(int argc, char** argv, Options* opt) {
  int res = 0;
  char flag;
  int long_option_index = 0;
  while (!res && ((flag = getopt_long(argc, argv, shortFlags, longFlags,
                                      &long_option_index)) != -1)) {
    if (setFlag(flag, opt)) {
      res = 1;
    }
  }
  if (!opt->e && !opt->f && argc - optind > 1) {
    addPattFromStr(opt, argv[optind]);
  }

  if (opt->l) {
    opt->c = false;
  }
  if (opt->f && opt->size == 0 && !opt->v) {
    res = 1;
  }
  if (!opt->f && opt->size == 0 && res == 0) {
    printInvalidOption();
    res = 1;
  }
  return res;
}

void addPattFromStr(Options* opt, const char* const str) {
  opt->patterns = realloc(opt->patterns, ++(opt->size) * sizeof(char*));
  opt->patterns[opt->size - 1] = calloc(strlen(str) + 1, sizeof(char));
  strcpy(opt->patterns[opt->size - 1], str);
}

int addPattFromFile(Options* opt, const char* fileName) {
  int res = 0;
  FILE* file = fopen(fileName, "r");
  if (file == NULL) {
    res = 1;
    fprintf(stderr, "./s21_grep: %s: No such file or directory\n", fileName);
  } else {
    char* line = readLineFromFile(file);
    // printf("-%p-\n", line);
    // if (line == NULL){
    //   addPattFromStr(opt, "\n");
    // }
    while (line != NULL) {
      if (line[0] == '\n' && line[1] == '\0') {
        line[0] = '\0';
      }

      addPattFromStr(opt, line);
      free(line);
      line = readLineFromFile(NULL);
    }
    fclose(file);
  }
  return res;
}

void fillReallocLine(void* tmp, char* line, size_t saveSize, size_t realSize) {
  if (tmp != NULL) {
    for (size_t i = saveSize; i < realSize; ++i) {
      line[i] = '\0';
    }
  }
}

char* readLineFromFile(FILE* file) {
  char* res = NULL;
  int exit = 0;
  static FILE* f;
  if (file != NULL) {
    f = file;
  }

  if (f != NULL) {
    res = calloc(LINE_BUFF + 1, sizeof(char));
    size_t realSize = LINE_BUFF;
    size_t currSize = 0;
    char symbol = fgetc(f);
    while (!feof(f) && !exit) {
      if (currSize >= realSize) {
        int saveSize = realSize;
        realSize += LINE_BUFF;
        void* tmp = realloc(res, realSize + 1);
        exit = tmp == NULL ? 2 : exit;
        res = tmp != NULL ? tmp : res;
        fillReallocLine(tmp, res, saveSize + 1, realSize + 1);
      }
      if (symbol == '\n' && !exit) {
        res[currSize++] = '\0';
        exit = 1;
      } else if (!exit) {
        res[currSize++] = symbol;
        symbol = fgetc(f);
      }
    }
    if (feof(f)) {
      res[currSize++] = '\0';
      f = NULL;
    }
  }
  if ((f == NULL && res != NULL && res[0] == '\0') || exit == 2) {
    free(res);
    res = NULL;
  }
  return res;
}

void processFile(int filesCount, char** filesPath, Options* opt) {
  FILE* current_file = NULL;
  char* fileName = NULL;
  for (int i = 0; i < filesCount; ++i) {
    fileName = filesPath[i];
    current_file = fopen(fileName, "r");
    if (current_file == NULL) {
      if (!opt->s) {
        fprintf(stderr, "s21_grep: %s: No such file or directory\n", fileName);
      }
      continue;
    }
    printFile(current_file, fileName, filesCount, opt);
    fclose(current_file);
  }
}

void printMatches(const Matches* mat, int countTab) {
  for (int i = 0; i < countTab; ++i) {
    printf("\t");
  }
  printf("count resMatches:%ld\n", mat->size);
  for (int i = 0; i < countTab; ++i) {
    printf("\t");
  }
  printf("pos(len):");
  for (size_t j = 0; j < mat->size; ++j) {
    printf("%d(%d) ", mat->pos[j], mat->len[j]);
  }
  printf("\n");
}

void printFile(FILE* current_file, const char* fileName, const int filesCount,
               const Options* opt) {
  char* line = readLineFromFile(current_file);
  int lineCount = 1;
  bool linePrint = false;
  int matchesCount = 0;
  Matches matches;
  Matches midMatches;
  Matches resMatches;
  matchesInit(&matches);
  matchesInit(&midMatches);
  matchesInit(&resMatches);
  while (line != NULL) {
    for (size_t i = 0; i < opt->size; ++i) {
      findMatches(&(opt->regexes[i]), opt->compilerRegex[i], line, &matches);
      matchesAddMatches(&midMatches, &matches);
      matchesFree(&matches);
    }
    matchesSort(&midMatches);
    processMatches(&resMatches, &midMatches);
    linePrint = !matchesIsEmpty(&resMatches);
    linePrint = opt->v ? !linePrint : linePrint;
    if ((opt->c || opt->l) && linePrint) {
      ++matchesCount;
    }
    if (!opt->c && !opt->l && linePrint) {
      LineFile lineFile = {line, lineCount, fileName, filesCount};
      if (!opt->o) {
        printLine(&lineFile, &resMatches, opt);
      } else {
        printLineWithFlagO(&lineFile, &resMatches, opt);
      }
    }
    free(line);
    matchesFree(&midMatches);
    matchesFree(&resMatches);
    line = readLineFromFile(NULL);
    ++lineCount;
  }
  if (opt->c) {
    printFileName(fileName, filesCount, opt);
    printf("%d\n", matchesCount);
  }
  if (opt->l && matchesCount > 0) {
    PURPLE_COLOR
    printf("%s\n", fileName);
    CLEAR_COLOR
  }
  free(line);
}

void printLine(const LineFile* lineFile, const Matches* matches,
               const Options* opt) {
  printFileName(lineFile->fileName, lineFile->filesCount, opt);
  printLineCount(lineFile->lineCount, opt);
  for (size_t i = 0; i < strlen(lineFile->line); ++i) {
    if (symbolIsMatches(i, matches)) {
      RED_COLOR
    }
    printf("%c", lineFile->line[i]);
    CLEAR_COLOR
  }
  printf("\n");
}

void printFileName(const char* fileName, const int filesCount,
                   const Options* opt) {
  if (filesCount > 1 && !opt->h) {
    PURPLE_COLOR
    printf("%s", fileName);
    TURQUOISE_COLOR
    printf(":");
    CLEAR_COLOR
  }
}

void printLineCount(const int lineCount, const Options* opt) {
  if (opt->n) {
    GREEN_COLOR
    printf("%d", lineCount);
    TURQUOISE_COLOR
    printf(":");
    CLEAR_COLOR
  }
}

void printLineWithFlagO(const LineFile* lineFile, const Matches* matches,
                        const Options* opt) {
  for (size_t i = 0; i < matches->size; ++i) {
    if (matches->len[i] != 0) {
      printFileName(lineFile->fileName, lineFile->filesCount, opt);
      printLineCount(lineFile->lineCount, opt);
      for (int j = matches->pos[i]; j < matches->pos[i] + matches->len[i];
           ++j) {
        printf("%c", lineFile->line[j]);
      }
      printf("\n");
    }
  }
}

int findMatches(regex_t* reg, const int compilerRegex, const char* str,
                Matches* matches) {
  regmatch_t match;
  int reti;
  size_t offset = 0;
  int matchCount = 0;
  while (compilerRegex &&
         ((reti = regexec(reg, str + offset, 1, &match, 0)) == 0)) {
    if (match.rm_so == -1) {
      break;
    }
    matchCount++;
    matchesAdd(matches, match.rm_so + offset, match.rm_eo - match.rm_so);
    if (match.rm_so == 0 && match.rm_eo == 0) {
      break;
    }
    offset += match.rm_eo;
    if (strlen(str) <= offset) {
      break;
    }
  }
  return matchCount;
}

void processMatches(Matches* dct, const Matches* src) {
  for (size_t i = 0; i < src->size; ++i) {
    int srcPos = src->pos[i];
    int srcEnd = src->pos[i] + src->len[i];
    int found = 0;

    for (size_t j = 0; j < dct->size; ++j) {
      int dctPos = dct->pos[j];
      int dctEnd = dct->pos[j] + dct->len[j];

      if (srcPos == dctPos && src->len[i] > dct->len[j]) {
        matchesUpdate(dct, j, dctPos, src->len[i]);
      }
      if (srcPos == dctPos) {
        found = 1;
      }
      if (srcPos < dctPos && dctPos < srcEnd) {
        matchesUpdate(dct, j, src->pos[i], src->len[i]);
        found = 1;
      }
      if (dctPos <= srcPos && srcPos < dctEnd) {
        found = 1;
      }
    }

    if (!found) {
      matchesAdd(dct, src->pos[i], src->len[i]);
    }
  }
}

bool symbolIsMatches(size_t index, const Matches* matches) {
  bool res = false;
  for (size_t j = 0; j < matches->size; ++j) {
    int matchesPos = matches->pos[j];
    int matchesLen = matches->pos[j] + matches->len[j];
    if ((size_t)matchesPos <= index && index < (size_t)matchesLen) {
      res = true;
      break;
    }
  }
  return res;
}

void matchesInit(Matches* matches) {
  matches->pos = NULL;
  matches->len = NULL;
  matches->size = 0;
}

void matchesFree(Matches* matches) {
  free(matches->pos);
  matches->pos = NULL;
  free(matches->len);
  matches->len = NULL;
  matches->size = 0;
}

void matchesAdd(Matches* matches, int pos, int len) {
  ++matches->size;
  matches->pos = realloc(matches->pos, matches->size * sizeof(matches->pos[0]));
  matches->len = realloc(matches->len, matches->size * sizeof(matches->len[0]));
  matches->pos[matches->size - 1] = pos;
  matches->len[matches->size - 1] = len;
}

void matchesAddMatches(Matches* dst, Matches* src) {
  for (size_t i = 0; i < src->size; ++i) {
    matchesAdd(dst, src->pos[i], src->len[i]);
  }
}

void matchesUpdate(Matches* matches, size_t index, int newPos, int newLen) {
  if (index < matches->size) {
    matches->pos[index] = newPos;
    matches->len[index] = newLen;
  }
}

void swap(int* a, int* b) {
  int c = *a;
  *a = *b;
  *b = c;
}

void matchesSort(Matches* matches) {
  for (long long i = 0; i < ((long long)matches->size) - 1; ++i) {
    for (long long j = 0; j < ((long long)matches->size) - i - 1; ++j) {
      if (matches->pos[j] > matches->pos[j + 1]) {
        swap(matches->pos + j, matches->pos + j + 1);
        swap(matches->len + j, matches->len + j + 1);
      }
    }
  }
}

bool matchesIsEmpty(Matches* matches) { return matches->size <= 0; }

void optionInit(Options* opt) {
  opt->patterns = NULL;
  opt->regexes = NULL;
  opt->size = 0;
  opt->c = false;
  opt->e = false;
  opt->f = false;
  opt->h = false;
  opt->i = false;
  opt->l = false;
  opt->n = false;
  opt->o = false;
  opt->s = false;
  opt->v = false;
}

void optionFree(Options* opt) {
  if (opt->patterns != NULL) {
    for (size_t i = 0; i < opt->size; ++i) {
      free(opt->patterns[i]);
    }
    free(opt->patterns);
    opt->patterns = NULL;
  }
  if (opt->regexes != NULL) {
    for (size_t i = 0; i < opt->size; ++i) {
      regfree(opt->regexes + i);
    }
    free(opt->regexes);
    opt->regexes = NULL;
    free(opt->compilerRegex);
    opt->compilerRegex = NULL;
  }
}

int optionCompileRegexes(Options* opt) {
  int optionRegex = 0;
  int res = 0;
  if (opt->i) {
    optionRegex |= REG_ICASE;
  }
  char errorMessage[100];
  opt->regexes = calloc(opt->size, sizeof(regex_t));
  opt->compilerRegex = calloc(opt->size, sizeof(int));
  for (size_t i = 0; i < opt->size; i++) {
    int r = regcomp(&(opt->regexes[i]), opt->patterns[i], optionRegex);
    if (r != 0) {
      regerror(r, &(opt->regexes[i]), errorMessage, sizeof(errorMessage));
      fprintf(stderr, "regex compiler error: %s\n", errorMessage);
      regfree(&(opt->regexes[i]));
      res = 1;
      opt->compilerRegex[i] = 0;
    } else {
      opt->compilerRegex[i] = 1;
    }
  }
  return res;
}

void runGrep(int argc, char** argv) {
  Options opt;
  optionInit(&opt);
  // printf("asd\n");

  bool next = 1;
  if (flagInit(argc, argv, &opt)) {
    next = !next;
  }
  if (next && !optionCompileRegexes(&opt)) {
    int freePattern = (int)(!opt.e && !opt.f);
    processFile(argc - optind - freePattern, argv + optind + freePattern, &opt);
  }
  optionFree(&opt);
}
