#pragma once
#include <stdbool.h>
#include <stdint.h>

/// Solana public key (32 bytes)
typedef struct {
  uint8_t bytes[32];
} Pubkey;

/// Raw account as serialized by Solana loader. Data follows this struct in memory.
typedef struct {
  uint8_t borrow_state;
  uint8_t is_signer;
  uint8_t is_writable;
  uint8_t executable;
  int32_t resize_delta;
  Pubkey key;
  Pubkey owner;
  uint64_t lamports;
  uint64_t data_len;
} Account;

/// Zero-copy wrapper around raw account pointer
typedef struct {
  Account *raw;
} AccountInfo;

typedef uint64_t ProgramResult; // 0 == success

typedef struct {
  const Pubkey *program_id;
  const AccountInfo *accounts; // array of count accounts
  uint64_t accounts_len;
  const uint8_t *ix_data;
  uint64_t ix_data_len;
} ProgramInput;
