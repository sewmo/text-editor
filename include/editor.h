#ifndef EDITOR_H
#define EDITOR_H

#include <stdlib.h>
#include <stdbool.h>

typedef enum {
  BOX_PAIR,
  TEXT_PAIR,
  SELECT_PAIR
} EditorPairs;

typedef struct {
  bool readOnly;

} EditorOptions;

typedef struct {
  char* chars;
  size_t size;
} EditorRow;

void editor_set_pair(EditorPairs pair, short foreground, short background);
int editor_start(char *filePath, EditorOptions *opt);

#endif
