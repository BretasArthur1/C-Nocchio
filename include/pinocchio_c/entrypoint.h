#pragma once
#include "types.h"
#include <stdint.h>

/// Zero-copy deserializer for Solana program input.
/// Parses the input buffer into program_id, accounts, and instruction_data.
/// Returns false on malformed input.
bool pinocchio_c_deserialize(const uint8_t *input, ProgramInput *out);

// Standard entrypoint function signature for user programs.
typedef ProgramResult (*ProcessInstructionFn)(
    const Pubkey *program_id,
    const AccountInfo *accounts,
    uint64_t accounts_len,
    const uint8_t *instruction_data,
    uint64_t instruction_len
);

/// Declares the Solana program entrypoint.
///
/// This macro generates the entrypoint function that Solana calls.
/// It deserializes the input and forwards it to your process_instruction.
///
/// Usage:
///   entrypoint(process_instruction)
///
/// Returns 0 on success, non-zero on error.
#define entrypoint(name)                                                   \
  __attribute__((visibility("default"), used, section(".text"))) int       \
  entrypoint(const uint8_t *input) {                                       \
    ProgramInput pi;                                                       \
    if (!pinocchio_c_deserialize(input, &pi))                              \
      return 1;                                                            \
    return (int)name(                                                      \
      pi.program_id,                                                       \
      pi.accounts,                                                         \
      pi.accounts_len,                                                     \
      pi.ix_data,                                                          \
      pi.ix_data_len                                                       \
    );                                                                     \
  }
