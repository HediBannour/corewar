# Corewar

The virtual machine of the Corewar game, in C: small programs called champions are loaded into the same circular memory, run in turn, and the last one that says it is alive wins.

- **Team:** 2 students
- **My part:** main author. Reading the `.cor` files and their header, creating the arena and placing the champions, recognising the instructions, keeping track of who is alive, and part of the instructions. The printf in `lib/` is also mine, from an earlier project.

## Build and run

Requirements: gcc, make (Linux).

```sh
make
./corewar -dump 50 alpha.cor beta.cor
```

```
The player 1(alpha) is alive.
The player 2(beta) is alive.
The player 2(beta) has won.
```

Options: `-dump N` stops after N cycles, `-n` sets the number of a champion, `-a` its load address.

The champions of this example come from [robotfactory](https://github.com/HediBannour/robotfactory), the assembler that turns `.s` files into `.cor` files. An interactive version of the game, written for my site, runs [in the browser](https://hedibannour.com/projects/#project-corewar).

## Known limits

- `live`, `ld`, `add`, `sub`, `and`, `or`, `xor`, `zjmp` and `aff` run. `st`, `sti`, `ldi`, `lld`, `lldi`, `fork` and `lfork` only wait for their number of cycles: they do nothing yet.
- Use `-dump`. Without it, the machine can read past the end of the memory and crash.

---

School project at Epitech (France). More projects: [hedibannour.com](https://hedibannour.com/#projects)
