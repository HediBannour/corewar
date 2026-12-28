# Corewar

The virtual machine of the Corewar game, in C: small programs called champions are loaded into the same circular memory, run in turn, and the last one that says it is alive wins.

- **Team:** 2 students
- **My part:** main author. Reading the `.cor` files and their header, creating the arena and placing the champions, recognising the instructions, keeping track of who is alive, and part of the instructions. The printf in `lib/` is also mine, from an earlier project.

## Build and run

Requirements: gcc, make (Linux).

```sh
make
./corewar examples/alpha.cor examples/beta.cor
```

```
The player 1(alpha) is alive.
The player 2(beta) is alive.
The player 2(beta) has won.
```

Options: `-dump N` stops after N cycles, `-n` sets the number of a champion, `-a` its load address.

The two champions, in [examples/](examples), come from [robotfactory](https://github.com/HediBannour/robotfactory), the assembler that turns `.s` files into `.cor` files. An interactive version of the game, written for my site, runs [in the browser](https://hedibannour.com/projects/#project-corewar).

## Corrected after the project

In December 2026 the memory, which was not circular, was corrected: without `-dump`, the machine read past its end and crashed. So were `zjmp`, which jumped one byte too far, `sub` and `aff`, which read a wrong register, and register numbers, which were not checked. 180 games between random champions now end without a memory error.

## Known limit

`live`, `add`, `sub`, `zjmp` and `aff` do their work. The other instructions are recognised and take their number of cycles, but they have no useful effect yet.

---

School project at Epitech (France). More projects: [hedibannour.com](https://hedibannour.com/projects/)
