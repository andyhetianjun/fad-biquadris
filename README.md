# Biquadris, CS246 A5
### Fall 2026 (Andy He, Daniel Zheng, Fay Wu)


What it is: A two-player game of Tetris written in C++, playable with graphic display (X11) or in a text-based interface.


## Build

```
make
```

(`make clean` to remove all build files)

## Run

```
./biquadris [options]
```

## Options
- `-text` (no graphics)
- `-seed <n>`
- `-scriptfile1 <file>`
- `-scriptfile2 <file>`
- `-startlevel <n>` (0-4)

## Commands

`left`, `right`, `down`, `clockwise`, `counterclockwise`, `drop`, `levelup`, `leveldown`,
`norandom <file>`, `random`, `sequence <file>`, `I`/`J`/`L`/`O`/`S`/`Z`/`T`, `restart`, `ghost`

## Bonus: Ghost block
Toggles a preview of where the current block will land, `ghost` command.
