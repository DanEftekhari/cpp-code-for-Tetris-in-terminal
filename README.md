# terminal tetris

simple tetris game that runs in your terminal. my first full c++ game project.

## what it is

- classic tetris gameplay
- runs in command line/terminal
- no external libraries needed
- works on windows and linux

## how to compile

### windows
```bash
g++ tetris.cpp -o tetris.exe
```

### linux/mac
```bash
g++ -std=c++11 tetris.cpp -o tetris
```

## how to run

### windows
```bash
tetris.exe
```

### linux/mac
```bash
./tetris
```

## controls

- `a` - move left
- `d` - move right
- `w` - rotate piece
- `s` - drop piece instantly
- `q` - quit game

## features

- all 7 tetris pieces (I, O, T, S, Z, J, L)
- line clearing with score
- collision detection
- game over when pieces reach top

## requirements

- c++ compiler (g++ recommended)
- terminal/command prompt

## notes

- minimal dependencies (just standard library)
- cross-platform (windows/linux/mac)
- ascii graphics only
- ~250 lines of code

## screenshots

```
TETRIS - Score: 300
Controls: A/D = left/right, W = rotate, S = drop
+----------+
|          |
|          |
|     #    |
|    ###   |
|          |
|          |
|          |
|          |
|          |
|          |
|          |
|          |
|          |
|          |
|          |
|  ##      |
| ###      |
| ####  #  |
|###### ## |
|##### ####|
+----------+
```

## license

feel free to use this code however you want