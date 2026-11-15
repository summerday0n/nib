# Nib

A small vim-style text editor for the terminal, written in C++17 with ncurses.

Nib has two modes, as in vim: **command mode** for moving around and running commands, and **insert mode** for typing text. It supports word motions, jumping to a line, and undo/redo.

```
 1 |hello world
 2 |foo.bar baz
   |
    ------------------------------------
    -- INSERT --            Ln 2 Col 12
```

## Requirements

- A C++17 compiler (`g++` or `clang++`)
- The ncurses library

On Ubuntu/Debian:

```bash
sudo apt install g++ libncurses-dev
```

On macOS, ncurses comes with the system. Install the compiler with `xcode-select --install`.

## Building

```bash
mkdir -p build
g++ -std=c++17 -O2 src/*.cpp -lncurses -o build/nib
```

## Running

```bash
./build/nib
```

The editor opens in command mode with an empty document. Type `:q` and press Enter to quit.

## Keys

### Command mode

| Key | Action |
|---|---|
| `h` `j` `k` `l` | Move left, down, up, right |
| `w` / `b` | Next / previous word |
| `^` / `$` | Start / end of line |
| `gg` / `G` | First / last line |
| `:47` Enter | Go to line 47 |
| `D` | Delete to end of line |
| `u` / `Ctrl+R` | Undo / redo |
| `i` | Enter insert mode |
| `:q` Enter | Quit |

### Insert mode

| Key | Action |
|---|---|
| Any printable key | Insert the character |
| Enter | Start a new line |
| Backspace | Delete the character before the cursor |
| Esc | Return to command mode |

## Behavior notes

- **Undo** works one character at a time. Cursor movement is not recorded, so `u` only undoes changes to the text.
- **Words** follow vim's rules: letters, digits and underscores form one kind of word, and other punctuation forms another, so `foo.bar` is three words. An empty line also counts as a word.
- **`h` and `l`** wrap to the previous or next line.
- The cursor can sit one place past the end of a line.
- **`:<number>`** keeps the cursor's column where possible. Numbers past the end go to the last line.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.