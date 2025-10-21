#pragma once
#include <stdint.h>

// Solana syscalls are function pointers at specific hash addresses

// sol_log_ syscall hash: 0x207559bd
#define sol_log_ ((void(*)(const char*, uint64_t))0x207559bd)

#define msg_l(s, n) sol_log_((const char*)(s), (uint64_t)(n))
#define msg(s)      sol_log_((const char*)(s), (uint64_t)(sizeof(s) - 1))
