#include "../include/parser.h"
#include "../include/commons.h"
#include "../include/editor.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void parse_args(int argc, char **argv, EditorOptions *opt) {
  if (argc == 1) {
    printf("IEDIT v%s:\n", IEDIT_VERSION);
    printf("Command line utility for reading from and writing to text files.\n");
    printf("Usage: iedit [FLAGS] [FILE]\n");
    exit(0);
  }

  if (argc == 2 && strcmp(argv[1], "--help") == 0) {
    printf("IEDIT v%s:\n", IEDIT_VERSION);
    printf("Command line utility for reading from and writing to text files.\n");
    printf("-v: Prints the current version number of iedit and exits.\n");
    printf("-r: Opens iedit in read-only mode.\n");
    printf("Usage: iedit [FLAGS] [FILE]\n");
    printf("Flags are optional and can be skipped, the editor will open with default settings.\n");
    exit(0);
  }

  if (argc == 2 && strcmp(argv[1], "-v") == 0) {
    printf("Version: %s\n", IEDIT_VERSION);
    exit(0);
  }

  if (argc == 2 && argv[1][0] == '-') {
    printf("File names cannot start with a dash, as that signifies an argument.\n");
    printf("Usage: iedit [FLAGS] [FILE]\n");
    exit(1);
  }

  int enteredFlags = argc - 2;

  for (int i = 0; i < enteredFlags; i++) {
    if (strcmp(argv[i+1], "-r") == 0) { opt->readOnly = true; continue; }
    printf("Detected unknown flags! Run 'iedit --help' for documentation on flags.\n");
    printf("Usage: iedit [FLAGS] [FILE]\n");
    exit(1);
  }
}
