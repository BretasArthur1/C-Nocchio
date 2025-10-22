#include "../include/pinocchio_c/types.h"
#include "../include/pinocchio_c/syscalls.h"
#include "../include/pinocchio_c/entrypoint.h"

ProgramResult process_instruction(
  const Pubkey      *program_id,
  const AccountInfo *accounts, uint64_t accounts_len,
  const uint8_t     *instruction_data, uint64_t instruction_len
) {
  (void)program_id; (void)accounts; (void)accounts_len;
  (void)instruction_data; (void)instruction_len;

  // Inline the string directly
  static const char message[] = "Hello from C-nocchio!";
  msg_l(message, sizeof(message) - 1);
  return 0; // success
}

entrypoint(process_instruction)
