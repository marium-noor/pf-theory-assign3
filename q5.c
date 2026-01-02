#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define INITIAL_CAPACITY 4
static void fatal(const char *msg) {
  perror(msg);
  exit(EXIT_FAILURE);
}
char *readLineFromStream(FILE *stream) {
  if (!stream) return NULL;
  size_t bufcap = 128;
  size_t len = 0;
  char *buf = malloc(bufcap);
  if (!buf) fatal("malloc failed in readLineFromStream");
  int c;
  while ((c = fgetc(stream)) != EOF) {
    if (len + 1 >= bufcap) {
      size_t newcap = bufcap * 2;
      char *tmp = realloc(buf, newcap);
      if (!tmp) { free(buf); fatal("realloc failed in readLineFromStream"); }
      buf = tmp;
      bufcap = newcap;
    }
    buf[len++] = (char)c;
    if (c == '\n') break;         // include newline in buffer (keeps parity with getline)
  }

  if (len == 0 && c == EOF) {        // no data read
    free(buf);
    return NULL;
  }

  buf[len] = '\0';
  // Optionally trim trailing newline (up to you). We'll remove trailing newline for storing.
  if (len > 0 && buf[len-1] == '\n') buf[len-1] = '\0';

  // shrink buffer to exact size
  char *exact = realloc(buf, len + 1);
  if (!exact) { /* if realloc fails, keep original buffer (still valid) */ exact = buf; }
  return exact;
}

/* ---------- Editor structure helpers ---------- */
/* We will pass pointers to lines, count and capacity so functions can update them. */

/* Ensure capacity >= needed (grows by doubling). */
void ensureCapacity(char ***linesPtr, size_t *capacityPtr, size_t needed) {
  if (*capacityPtr >= needed) return;

  size_t newcap = (*capacityPtr == 0) ? INITIAL_CAPACITY : *capacityPtr;
  while (newcap < needed) newcap *= 2;

  char **tmp = realloc(*linesPtr, newcap * sizeof(char *));
  if (!tmp) fatal("realloc failed in ensureCapacity");
  *linesPtr = tmp;
  *capacityPtr = newcap;
}

/* Insert line at index (0..count). text is a C string (will be copied). */
void insertLine(char ***linesPtr, size_t *countPtr, size_t *capacityPtr, size_t index, const char *text) {
  if (index > *countPtr) {
    fprintf(stderr, "insertLine: index %zu out of range (0..%zu)\n", index, *countPtr);
    return;
  }

  ensureCapacity(linesPtr, capacityPtr, (*countPtr) + 1);

  /* Shift pointers to make room (shift by one pointer) */
  if (index < *countPtr) {
    memmove(&(*linesPtr)[index + 1], &(*linesPtr)[index], ((*countPtr) - index) * sizeof(char *));
  }

  /* allocate exact-sized memory for the new line */
  size_t len = strlen(text);
  char *copy = malloc(len + 1);
  if (!copy) fatal("malloc failed in insertLine");
  memcpy(copy, text, len + 1);

  (*linesPtr)[index] = copy;
  (*countPtr)++;
}

/* Delete line at index (0..count-1) */
void deleteLine(char ***linesPtr, size_t *countPtr, size_t *capacityPtr, size_t index) {
  if (*countPtr == 0) {
    fprintf(stderr, "deleteLine: buffer empty\n");
    return;
  }
  if (index >= *countPtr) {
    fprintf(stderr, "deleteLine: index %zu out of range (0..%zu)\n", index, (*countPtr)-1);
    return;
  }

  /* free the string memory */
  free((*linesPtr)[index]);

  /* shift pointers left to fill the hole */
  if (index < (*countPtr) - 1) {
    memmove(&(*linesPtr)[index], &(*linesPtr)[index + 1], ((*countPtr) - index - 1) * sizeof(char *));
  }
  (*countPtr)--;

  /* Optionally shrink capacity if much larger - but we provide shrinkToFit separately */
}

/* Print all lines with indices */
void printAllLines(char **lines, size_t count) {
  if (count == 0) {
    printf("[empty]\n");
    return;
  }
  for (size_t i = 0; i < count; ++i) {
    printf("%zu: %s\n", i, lines[i]);
  }
}

/* Free all allocated memory and set count to 0 and free pointer array */
void freeAll(char ***linesPtr, size_t *countPtr, size_t *capacityPtr) {
  if (*linesPtr) {
    for (size_t i = 0; i < *countPtr; ++i) {
      free((*linesPtr)[i]);
    }
    free(*linesPtr);
  }
  *linesPtr = NULL;
  *countPtr = 0;
  *capacityPtr = 0;
}

/* Reallocate pointer array to shrink to fit exactly count */
void shrinkToFit(char ***linesPtr, size_t count, size_t *capacityPtr) {
  if (*capacityPtr == count) return;
  if (count == 0) {
    free(*linesPtr);
    *linesPtr = NULL;
    *capacityPtr = 0;
    return;
  }
  char **tmp = realloc(*linesPtr, count * sizeof(char *));
  if (!tmp) fatal("realloc failed in shrinkToFit");
  *linesPtr = tmp;
  *capacityPtr = count;
}

/* ---------- File operations ---------- */

/* Save current lines to file (one line per file line) */
void saveToFile(const char *filename, char **lines, size_t count) {
  FILE *f = fopen(filename, "w");
  if (!f) {
    fprintf(stderr, "saveToFile: cannot open '%s' for writing: %s\n", filename, strerror(errno));
    return;
  }
  for (size_t i = 0; i < count; ++i) {
    /* write the line and newline */
    if (fprintf(f, "%s\n", lines[i]) < 0) {
      fprintf(stderr, "saveToFile: write error: %s\n", strerror(errno));
      fclose(f);
      return;
    }
  }
  fclose(f);
  printf("Saved %zu lines to '%s'\n", count, filename);
}
/* Load lines from file into dynamic structure (existing buffer will be freed) */
void loadFromFile(const char *filename, char ***linesPtr, size_t *countPtr, size_t *capacityPtr) {
  FILE *f = fopen(filename, "r");
  if (!f) {
    fprintf(stderr, "loadFromFile: cannot open '%s' for reading: %s\n", filename, strerror(errno));
    return;
  }
  /* free existing contents */
  freeAll(linesPtr, countPtr, capacityPtr);
  /* read lines one by one and insert at end */
  char *ln;
  while ((ln = readLineFromStream(f)) != NULL) {
    ensureCapacity(linesPtr, capacityPtr, (*countPtr) + 1);
    (*linesPtr)[(*countPtr)++] = ln; /* ln already malloc'ed with exact size */
  }
  fclose(f);
  printf("Loaded %zu lines from '%s'\n", *countPtr, filename);
}
/* ---------- Simple command-line UI for testing ---------- */
void printHelp(void) {
  puts("Commands:");
  puts(" add        -> append new line (reads from stdin)");
  puts(" insert <i>     -> insert new line at index i (0-based)");
  puts(" delete <i>     -> delete line at index i (0-based)");
  puts(" print       -> print all lines");
  puts(" save <filename>  -> save buffer to file");
  puts(" load <filename>  -> load buffer from file (replaces current)");
  puts(" shrink       -> shrinkToFit to current count");
  puts(" free        -> free all lines (empties buffer)");
  puts(" help        -> show this help");
  puts(" exit        -> quit");
}
/* ---------- Main: interactive loop ---------- */
int main(void) {
  char **lines = NULL;
  size_t count = 0, capacity = 0;
  printf("Minimal Line-based Editor (type 'help' for commands)\n");
  char cmd[64];
  printHelp();
  while (1) {
    printf("> ");
    if (scanf("%63s", cmd) != 1) break;
    if (strcmp(cmd, "add") == 0) {
      /* consume leftover newline before reading line */
      int ch = getchar(); (void)ch;
      printf("Enter line: ");
      char *ln = readLineFromStream(stdin);
      if (!ln) ln = strdup(""); /* empty line */
      ensureCapacity(&lines, &capacity, count + 1);
      lines[count++] = ln;	
    } else if (strcmp(cmd, "insert") == 0) {
      int idx;
      if (scanf("%d", &idx) != 1) {
        fprintf(stderr, "insert requires an index\n");
        int c = getchar(); (void)c; /* flush rest */
        continue;
      }
      int ch = getchar(); (void)ch; /* consume newline */
      printf("Enter line to insert at %d: ", idx);
      char *ln = readLineFromStream(stdin);
      if (!ln) ln = strdup("");
      insertLine(&lines, &count, &capacity, (size_t)idx, ln);
      free(ln); /* insertLine makes its own copy, so free the temporary */
    } else if (strcmp(cmd, "delete") == 0) {
      int idx;
      if (scanf("%d", &idx) != 1) {
        fprintf(stderr, "delete requires an index\n");
        int c = getchar(); (void)c;
        continue;
      }
      deleteLine(&lines, &count, &capacity, (size_t)idx);
    } else if (strcmp(cmd, "print") == 0) {
      printAllLines(lines, count);

    } else if (strcmp(cmd, "save") == 0) {
      char filename[512];
      if (scanf("%511s", filename) != 1) {
        fprintf(stderr, "save requires a filename\n");
        continue;
      }
      saveToFile(filename, lines, count);
    } else if (strcmp(cmd, "load") == 0) {
      char filename[512];
      if (scanf("%511s", filename) != 1) {
        fprintf(stderr, "load requires a filename\n");
        continue;
      }
      loadFromFile(filename, &lines, &count, &capacity);
    } else if (strcmp(cmd, "shrink") == 0) {
      shrinkToFit(&lines, count, &capacity);
      printf("Shrunk capacity to %zu\n", capacity);
    } else if (strcmp(cmd, "free") == 0) {
      freeAll(&lines, &count, &capacity);
      printf("Buffer cleared\n");
    } else if (strcmp(cmd, "help") == 0) {
      printHelp();
    } else if (strcmp(cmd, "exit") == 0) {
      break;
    } else {
      printf("Unknown command '%s' (type 'help' for commands)\n", cmd);
      /* flush the rest of the input line */
      int c;
      while ((c = getchar()) != '\n' && c != EOF) ;
    }
  }
  /* cleanup */
  freeAll(&lines, &count, &capacity);
  printf("Exiting. Goodbye.\n");
  return 0;
}