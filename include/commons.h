#ifndef COMMONS_H
#define COMMONS_H

#define IEDIT_VERSION "0.0.1"
#define FLAGS 2
#define DESTROY_WINDOW(w) \
  werase(w);              \
  wrefresh(w);            \
  delwin(w);

#endif
