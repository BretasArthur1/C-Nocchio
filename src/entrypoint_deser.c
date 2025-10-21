#include <stdint.h>
#include <stdbool.h>
#include "pinocchio_c/types.h"

// Solana passes input as: (program_id*, accounts*, accounts_len, data*, data_len)
bool pinocchio_c_deserialize(const uint8_t *input, ProgramInput *out) {
  if (!input || !out)
    return false;

  // Solana C ABI
  typedef struct {
    const Pubkey *program_id;
    AccountInfo  *accounts;
    uint64_t      accounts_len;
    const uint8_t *instruction_data;
    uint64_t      instruction_data_len;
  } SolanaInput;

  const SolanaInput *params = (const SolanaInput*)input;

  // Store in output
  out->program_id = params->program_id;
  out->accounts = params->accounts;
  out->accounts_len = params->accounts_len;
  out->ix_data = params->instruction_data;
  out->ix_data_len = params->instruction_data_len;
  
  return true;
}
