#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef struct { uint8_t bytes[32]; } Pubkey;

typedef struct {
  // read-only views into the loader-provided memory
  uint8_t *data;
  uint64_t data_len;

  Pubkey  *key;       // pointer into loader memory (zero-copy)
  Pubkey  *owner;     // "
  uint64_t *lamports; // "
  uint64_t  rent_epoch;

  bool is_signer;
  bool is_writable;
  bool executable;
} AccountInfo;

typedef uint64_t ProgramResult;       // 0 == success

typedef struct {
  const Pubkey       *program_id;
  const AccountInfo  *accounts;       // array of count accounts
  uint64_t            accounts_len;
  const uint8_t      *ix_data;
  uint64_t            ix_data_len;
} ProgramInput;
