#include "../include/pinocchio_c/types.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MAX_ACCOUNTS 254 // u8 max value - 1
#define NON_DUP_MARKER 0xFF
#define BPF_ALIGN_OF_U128 8
#define MAX_PERMITTED_DATA_INCREASE (10 * 1024)
#define STATIC_ACCOUNT_DATA (sizeof(Account) + MAX_PERMITTED_DATA_INCREASE)

static AccountInfo parsed_accounts[MAX_ACCOUNTS];

/// Zero-copy deserializer for Solana program input.
/// Parses accounts, instruction data, and program ID from the input buffer.
/// Accounts are limited to MAX_ACCOUNTS; excess accounts are skipped but pointer is advanced.
bool pinocchio_c_deserialize(const uint8_t *input, ProgramInput *out) {
  if (!input || !out)
    return false;

  uint8_t *ptr = (uint8_t *)input;

  uint64_t num_accounts = *(uint64_t *)ptr;
  ptr += sizeof(uint64_t);

  uint64_t accounts_to_process =
      num_accounts > MAX_ACCOUNTS ? MAX_ACCOUNTS : num_accounts;

  for (uint64_t i = 0; i < accounts_to_process; i++) {
    Account *account_ptr = (Account *)ptr;
    ptr += sizeof(uint64_t);

    if (account_ptr->borrow_state != NON_DUP_MARKER) {
      uint8_t dup_index = account_ptr->borrow_state;
      if (dup_index >= i)
        return false;
      parsed_accounts[i] = parsed_accounts[dup_index];
    } else {
      parsed_accounts[i].raw = account_ptr;
      ptr += STATIC_ACCOUNT_DATA + (size_t)account_ptr->data_len;
      ptr = (uint8_t *)(((uintptr_t)ptr + 7) & ~(uintptr_t)7);
    }
  }

  for (uint64_t i = accounts_to_process; i < num_accounts; i++) {
    Account *account_ptr = (Account *)ptr;
    ptr += sizeof(uint64_t);

    if (account_ptr->borrow_state == NON_DUP_MARKER) {
      ptr += STATIC_ACCOUNT_DATA + (size_t)account_ptr->data_len;
      ptr = (uint8_t *)(((uintptr_t)ptr + 7) & ~(uintptr_t)7);
    }
  }

  uint64_t ix_data_len = *(uint64_t *)ptr;
  ptr += sizeof(uint64_t);

  const uint8_t *ix_data = ptr;
  ptr += ix_data_len;

  const Pubkey *program_id = (const Pubkey *)ptr;

  out->program_id = program_id;
  out->accounts = parsed_accounts;
  out->accounts_len = accounts_to_process;
  out->ix_data = ix_data;
  out->ix_data_len = ix_data_len;

  return true;
}
