#pragma once
#include <stdint.h>
#include "types.h"

// Returns false on malformed input
bool pinocchio_c_deserialize(const uint8_t *input, ProgramInput *out);

ProgramResult process_instruction(
  const Pubkey      *program_id,
  const AccountInfo *accounts, uint64_t accounts_len,
  const uint8_t     *instruction_data, uint64_t instruction_len
);

// Macro that defines the real SBF entrypoint and calls user function
#define entrypoint(name)                                      \
  __attribute__((visibility("default"), used, section(".text"))) \
  int entrypoint(const uint8_t *input) {                      \
    ProgramInput pi;                                          \
    if (!pinocchio_c_deserialize(input, &pi)) {               \
      return 1;                                               \
    }                                                         \
    return (int)name(pi.program_id, pi.accounts, pi.accounts_len, \
                     pi.ix_data, pi.ix_data_len);             \
  }
