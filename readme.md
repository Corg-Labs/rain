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
