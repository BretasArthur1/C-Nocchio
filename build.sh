#!/usr/bin/env bash
set -e

# Simple build script for C-nocchio

PROGRAM="${1:-hello}"
OUT_DIR="build"
OUT_FILE="$OUT_DIR/program.so"

echo "Building: $PROGRAM"

# Create output directory
mkdir -p "$OUT_DIR"

# Compile to LLVM bitcode
echo "==> Compiling to bitcode..."
clang -target bpfel-unknown-unknown -O2 -Iinclude -emit-llvm \
  -fno-builtin -nostdlib -c \
  "examples/${PROGRAM}.c" -o "$OUT_DIR/${PROGRAM}.bc"

clang -target bpfel-unknown-unknown -O2 -Iinclude -emit-llvm \
  -fno-builtin -nostdlib -c \
  src/entrypoint_deser.c -o "$OUT_DIR/entrypoint_deser.bc"

# Link bitcode
echo "==> Linking bitcode..."
llvm-link "$OUT_DIR/${PROGRAM}.bc" "$OUT_DIR/entrypoint_deser.bc" \
  -o "$OUT_DIR/linked.bc"

echo "==> Creating Solana BPF binary..."
sbpf-linker --cpu v3 --export entrypoint \
  --output "$OUT_FILE" "$OUT_DIR/linked.bc" 2>&1 | grep -v "unable to open LLVM" || true

# Verify output
if [ -f "$OUT_FILE" ] && [ $(stat -f%z "$OUT_FILE") -gt 200 ]; then
  SIZE=$(stat -f%z "$OUT_FILE")
  echo "✓ Success! Built $OUT_FILE ($SIZE bytes)"
  echo ""
  echo "Deploy with:"
  echo "  solana program deploy $OUT_FILE"
else
  echo "✗ Build failed"
  exit 1
fi
