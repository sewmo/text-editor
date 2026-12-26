#include "../include/editor.h"
#include "../include/commons.h"
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
* Store the contents of the file in an array of row structs.
* Create a subroutine to append a string of characters to a row, with a given size.
* Reserve the editor_open() subroutine for opening the file, reading its contents, and storing it in rows.
* Let editor_start() handle the orchestration.
*
*
*
*/

typedef struct {
  int cx, cy;
  char *fileName;
  FILE *fileStream;
  WINDOW *win;
  int rows;
  int cols;
  EditorOptions *opt;
} EditorConfig;

static EditorConfig editor;

static void editor_create_win(WINDOW **win) {
  int rows = getmaxy(stdscr);
  int cols = getmaxx(stdscr);

  *win = newwin(rows, cols, 0, 0);
  wattron(*win, BOX_PAIR);
  box(*win, ACS_VLINE, ACS_HLINE);
  mvwprintw(*win, 0, cols / 2 - 10, "iedit v%s", IEDIT_VERSION);
  wrefresh(*win);
}

static void editor_get_xy(WINDOW *win, int *rows, int *cols) {
  *rows = getmaxy(win);
  *cols = getmaxx(win);
}

static void editor_init() {
  initscr();
  noecho();
  cbreak();
  keypad(stdscr, TRUE);
  curs_set(0);

  if (has_colors() == FALSE) {
    endwin();
    fprintf(stderr, "Your terminal does not support colors!\n");
    exit(1);
  }

  start_color();
  init_pair(BOX_PAIR, COLOR_BLACK, COLOR_WHITE);
  init_pair(TEXT_PAIR, COLOR_BLACK, COLOR_WHITE);
  init_pair(SELECT_PAIR, COLOR_WHITE, COLOR_WHITE);
}

static void editor_open_file() {
  if (editor.opt->readOnly == true) editor.fileStream = fopen(editor.fileName, "r");
  else                            { editor.fileStream = fopen(editor.fileName, "r+"); }

  if (editor.fileStream == NULL) {
    DESTROY_WINDOW(editor.win);
    endwin();
    fprintf(stderr, "iedit has encountered an error while opening the file!\n");
    exit(1);
  }
}

static void editor_process_keystrokes() {
  editor.cx = 1;
  editor.cy = 1;
  keypad(editor.win, TRUE);
  curs_set(1);
  wmove(editor.win, editor.cy, editor.cx);
  int ch;
  while (ch != 'q') {
    ch = wgetch(editor.win);

    switch (ch) 
    {
    case KEY_DOWN:  editor.cy++; break;
    case KEY_UP:    editor.cy--; break;
    case KEY_RIGHT: editor.cx++; break;
    case KEY_LEFT:  editor.cx--; break;
    }

    if (editor.cy >= editor.rows-1) editor.cy = editor.rows - 2;
    if (editor.cy <= 0)             editor.cy = 1;
    if (editor.cx >= editor.cols-1) editor.cx = editor.cols - 2;
    if (editor.cx <= 0)             editor.cx = 1;

    wmove(editor.win, editor.cy, editor.cx);
    wrefresh(editor.win);
  }
}

int editor_start(char *fileName, EditorOptions *opt) {
  editor.opt = opt;
  editor.fileName = fileName;

  editor_init();
  editor_open_file();

  editor_create_win(&editor.win);
  editor_get_xy(editor.win, &editor.rows, &editor.cols);

  char readBuff[512];
  editor.cx = 1;
  editor.cy = 1;
  while (fgets(readBuff, sizeof(readBuff), editor.fileStream) != NULL) {
    for (size_t i = 0; i < strlen(readBuff); i++) {
      if (readBuff[i] == '\n') {
        editor.cy++;
        editor.cx = 1;
        continue;
      }
      if (editor.cx >= editor.cols - 1) {
        editor.cy++;
        editor.cx = 1;
      }
      mvwaddch(editor.win, editor.cy, editor.cx, readBuff[i]);
      editor.cx++;
    }
  }

  if (ferror(editor.fileStream) != 0) {
    DESTROY_WINDOW(editor.win);
    endwin();
    fprintf(stderr, "iedit has encountered an error while reading the file stream!\n");
    return 1;
  }

  editor_process_keystrokes();

  fclose(editor.fileStream);
  DESTROY_WINDOW(editor.win);
  return 0;
}

void editor_set_pair(EditorPairs pair, short foreground, short background) {
  init_pair(pair, foreground, background);
}
