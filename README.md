# Geodesic

---

Geodesic is a tool for converting ARM64 bins to .c files (Decompiling). It focuses on Performance and uses intelligent but simple tricks for making the output smaller, faster and better.

### Why use Geodesic?

1\. Speed

Geodesic is aimed to be the fastest decompiler, it uses HLJ (High Level Jumping) for simulating Jumps in memory without predicting them or using JIT (Just In Time. Is Slow). And it optimizes every line of code. This makes the output light and really fast to run.



2\. Created and Audited by 1 person

The creation is slower, but the results are faster, better, more stable and easier to read and understand.

### How to use

after compiling the geodesic.c program using a C compiler, run the program with this arguments:

```
geodesic rom.bin output.c
```
rom.bin is the ARM64 file and output.c will be the decompiled version of the ARM64 file

### Current Progress

Opcodes (Base A64): 14/364

![Progress](https://progress-bar.xyz/14/?scale=354&width=250&progress_color=22c55e&as_percent=true)
