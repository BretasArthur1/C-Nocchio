# C-Nocchio

Pinocchio, but for C.

## What is this?

After Blueshift released [SBPF-Linker](https://github.com/blueshift-gg/sbpf-linker) and I saw the [Zignocchio](https://x.com/pyvitor/status/1980316612164268155), I dedcided to try writing my version but on C.

This is a tiny, zero-dependency PoC of writing Solana programs in C. It's inspired by [Pinocchio](https://github.com/anza-xyz/pinocchio) - same philosophy, different language.

The whole thing is about 100 lines of code. No fancy stuff, just:
- Direct syscalls to the Solana runtime
- Zero-copy deserialization (cast pointers, don't copy data)
- One simple macro to define your entrypoint

## Why?

Because sometimes you just want to write C.

## How it works

Write your program logic:

```c
#include "pinocchio_c/types.h"
#include "pinocchio_c/syscalls.h"
#include "pinocchio_c/entrypoint.h"

ProgramResult process_instruction(
  const Pubkey      *program_id,
  const AccountInfo *accounts, 
  uint64_t           accounts_len,
  const uint8_t     *instruction_data, 
  uint64_t           instruction_len
) {
  msg("Hello from C-Nocchio!");
  return 0;
}

entrypoint(process_instruction)
```

Build it:

```bash
./build.sh
```

Deploy it:

```bash
solana program deploy build/program.so
```

Invoke it:

```bash
# Install dependencies (first time only)
npm install @solana/web3.js

# Invoke your program
node invoke.js <PROGRAM_ID>
```

You'll see your message in the logs:
```
 Program logs:
  → Program log: Hello from C-nocchio!
```

That's it.

## Requirements

- Homebrew LLVM (`brew install llvm`)
- sbpf-linker (`cargo install sbpf-linker`)
- Solana CLI for deployment

## Project structure

```
include/pinocchio_c/
  ├── types.h       - Pubkey, AccountInfo, basic types
  ├── syscalls.h    - Solana syscalls (currently just logging)
  └── entrypoint.h  - Entrypoint macro + deserializer

src/
  └── entrypoint_deser.c - Input deserialization

examples/
  └── hello.c - Hello world example
```

## Building

The build process is simple:
1. Compile C to LLVM bitcode
2. Link bitcode files together
3. Run through sbpf-linker to create Solana BPF binary

The build script does all of this. Just run `./build.sh`.

## Status

This is a proof of concept. It works, it's deployable, but it's minimal by design.

Missing stuff you might want:
- More syscalls (CPI, crypto, PDAs, etc.)
- Memory allocator
- Better error handling
- More examples

Feel free to add them if you need them.

## Credit

Inspired by [Pinocchio](https://github.com/anza-xyz/pinocchio) by Anza and [zignocchio](https://github.com/vitorpy/zignocchio).

SO to the goats from Blueshift for [SBPF-Linker](https://github.com/blueshift-gg/sbpf-linker) that make this possible.
