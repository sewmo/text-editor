#include "../include/commons.h"
#include "../include/editor.h"
#include "../include/parser.h"
#include <ncurses.h>
#include <ncurses_dll.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
  EditorOptions opt = { .readOnly = false };

  parse_args(argc, argv, &opt);

  char *fileName = argv[argc-1];

  editor_start(fileName, &opt);

  endwin();
  printf("Exiting iedit.\n");
  return 0;
}
