# Digital Rain

Matrix-style digital rain in the terminal, written in C.

A small, self-contained demo written in **pure C** — no external libraries,
just the standard library and POSIX. Part of the [Corg-Labs](https://github.com/Corg-Labs)
collection of single-file C programs.

---

## How It Works

1. Each column tracks a falling 'drop' head and a trailing length
2. The head is drawn bright white, the tail in fading greens
3. Glyphs are picked at random every frame for the flicker effect
4. Drops wrap back to the top once they fall past the bottom

---

# Tutorial

This tutorial walks through the entire source (`rain.c`) step by step,
explaining the data structures, rendering pipeline, and ANSI escape sequences
that make the effect work.

## 1. Grid Dimensions and Column State

The terminal canvas is fixed at 80 columns by 40 rows:

```c
#define W 80
#define H 40
```

Each column is tracked by two parallel arrays:

```c
int drop[W];   // row index of the current drop head
int len[W];    // how many rows the tail spans (5–19)
```

At startup both are seeded with random values so columns start at different
positions and have different tail lengths, giving the illusion of independent
streams:

```c
for (int x = 0; x < W; x++){
    drop[x] = rand() % H;
    len[x]  = 5 + rand() % 15;
}
```

## 2. Signal Handling and Clean Shutdown

A `volatile` flag lets the main loop exit gracefully when the user presses
Ctrl-C:

```c
static volatile int running = 1;
static void stop(int s){ (void)s; running = 0; }
```

`signal(SIGINT, stop)` installs the handler before the loop begins. After the
loop the program resets the terminal (restore colours, show cursor, clear
screen) before returning:

```c
printf("\033[0m\033[?25h\033[2J\033[H");
```

## 3. Terminal Setup with ANSI Escape Codes

Before drawing anything, two escape sequences prepare the terminal:

```c
printf("\033[2J\033[?25l");   /* clear screen + hide cursor */
```

| Sequence | Effect |
|---|---|
| `\033[2J` | Erase the entire screen |
| `\033[?25l` | Hide the cursor so it doesn't flicker |

At the start of every frame the cursor is sent back to the home position
instead of clearing again — this avoids the flicker of a full clear:

```c
printf("\033[H");   /* move cursor to row 1, column 1 */
```

## 4. The Glyph Set and Random Flicker

Characters are drawn by picking randomly from a fixed string every time a cell
is rendered:

```c
const char *glyphs = "01<>|/\\=*+-#$@%&";
int gn = (int)strlen(glyphs);
...
char c = glyphs[rand() % gn];
```

Because a new random glyph is chosen on every frame for every visible cell, the
tail appears to shimmer — each character changes every 60 ms without any extra
bookkeeping.

## 5. Per-Cell Rendering Logic

For each cell `(x, y)` the renderer computes how far it sits behind the drop
head of column `x`:

```c
int head = drop[x];
int d    = head - y;
```

That distance `d` drives a three-tier colour scheme:

```c
if (d == 0)                          printf("\033[97m%c", c);    /* bright white head */
else if (d > 0 && d < len[x])        printf("\033[32m%c", c);    /* green body        */
else if (d == len[x])                printf("\033[2;32m%c", c);  /* dim green tail    */
else                                 printf(" ");                 /* blank             */
```

| `d` value | ANSI code | Visual role |
|---|---|---|
| 0 | `\033[97m` | White leading edge |
| 1 … len−1 | `\033[32m` | Bright green body |
| len | `\033[2;32m` | Dim green trailing edge |
| else | (space) | Empty column space |

## 6. Advancing and Wrapping Drops

After the entire frame is drawn, every drop head is advanced by one row. When
the tail has scrolled completely below the bottom of the grid, the drop is reset
to row 0 with a freshly randomised tail length:

```c
for (int x = 0; x < W; x++){
    drop[x]++;
    if (drop[x] - len[x] > H){ drop[x] = 0; len[x] = 5 + rand() % 15; }
}
```

The wrap condition `drop[x] - len[x] > H` ensures the entire tail — not just
the head — has passed off-screen before the column restarts.

## 7. Frame Timing

The animation runs at roughly 16–17 frames per second, controlled by a single
`usleep` call at the bottom of the loop:

```c
usleep(60000);   /* 60 ms ≈ 16.7 fps */
```

`fflush(stdout)` is called before the sleep so the complete frame is pushed to
the terminal in one shot, minimising tearing on buffered outputs.

---

## Build

```
gcc rain.c -o rain
```

## Run

```
./rain
```

## Controls

Press **Ctrl-C** to quit.
