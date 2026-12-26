# text-editor

iedit, a terminal text editor in C inspired by GNU nano.

**Created:** April 2026 or earlier  
**Last changed:** 18 May 2026

> **Status:** Unfinished. It can only view files so far.

## About

Opens a file in a full-screen terminal window and lets you move the cursor around. The goal is a re-implementation of GNU nano.

## Tools and libraries

- GCC and GNU Make
- [ncurses](https://invisible-island.net/ncurses/)

## Building

```
mkdir -p build
make
```

## Usage

```
$ ./iedit notes.txt
```

| Option | Meaning |
|---|---|
| `-r` | Open read-only |
| `-v` | Show the version |
| `--help` | Show help |

The arrow keys move the cursor and `q` quits.

## To do

- Typing and deleting text.
- Saving.
- Scrolling through files longer than the screen.
- Storing the file as an array of rows.

## Known bugs

- `editor_process_keystrokes` reads `ch` before giving it a value.
- Colours are set with the wrong value, so they don't show as intended.

## License

MIT, see [LICENSE](LICENSE).
