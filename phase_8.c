#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  uint64_t R[4]; // 按 64 位回绕，和汇编中的 add、sub、imul 一致
  long input[3];
  int pc;
  int halt;
} VM;

// 从 0xfd0a0 开始，每两个字节按小端序组成一条指令。
static const uint16_t program[] = {
    // PC 0..3：R0 = x, R1 = y, R2 = 0, R3 = 1
    0x0005,
    0x0145,
    0x0080,
    0x01c0,
    // PC 4..6：do { R2 += R1; R0 -= R3; } while (R0 != 0);
    0x0091,
    0x0036,
    0xfd07,
    // PC 7..9：检查 x * y == 119，失败则跳到 PC 23
    0x7700,
    0x0086,
    0x0d87,
    // PC 10..14：检查 y - x == 10，失败则跳到 PC 23
    0x0005,
    0x0046,
    0x0a00,
    0x0046,
    0x0847,
    // PC 15..22：检查 z == x*x + y*y 并停止
    0x00c5,
    0x00f2,
    0x0145,
    0x0052,
    0x00d1,
    0x0285,
    0x00b6,
    0x0084,
    // PC 23..24：令 R0 = 1，再检查 R0 == 0，必定失败
    0x0100,
    0x0004,
};

static void explode_bomb(void) {
  puts("Bomb exploded");
  exit(EXIT_FAILURE);
}

static void op_0(VM *vm, int d, int s2, int imm) {
  (void)s2;
  vm->R[d] = (uint64_t)imm;
}

static void op_1(VM *vm, int d, int s2, int imm) {
  (void)imm;
  vm->R[d] += vm->R[s2];
}

static void op_2(VM *vm, int d, int s2, int imm) {
  (void)imm;
  vm->R[d] *= vm->R[s2];
}

static void op_3(VM *vm, int d, int s2, int imm) {
  (void)imm;
  vm->R[d] ^= vm->R[s2];
}

static void op_4(VM *vm, int d, int s2, int imm) {
  (void)s2;
  (void)imm;
  if (vm->R[d] != 0)
    explode_bomb();
  vm->halt = 1;
}

static void op_5(VM *vm, int d, int s2, int imm) {
  (void)s2;
  if (imm < 0 || imm > 2)
    explode_bomb();
  vm->R[d] = (uint64_t)vm->input[imm];
}

static void op_6(VM *vm, int d, int s2, int imm) {
  (void)imm;
  vm->R[d] -= vm->R[s2];
}

static void op_7(VM *vm, int d, int s2, int imm) {
  (void)s2;
  // 取指时 pc 已自增，跳转偏移量相对于下一条指令。
  if (vm->R[d] != 0)
    vm->pc += imm;
}

typedef void (*Op)(VM *vm, int d, int s2, int imm);
static const Op op_table[] = {op_0, op_1, op_2, op_3, op_4, op_5, op_6, op_7};

void phase_8(char *s) {
  VM vm;
  int steps = 0;

  if (sscanf(s, "%ld %ld %ld", &vm.input[0], &vm.input[1], &vm.input[2]) != 3)
    explode_bomb();

  for (int i = 0; i < 4; i++)
    vm.R[i] = 0;

  vm.pc = 0;
  vm.halt = 0;

  while (!vm.halt) {
    if (vm.pc < 0 || (size_t)vm.pc >= sizeof program / sizeof program[0])
      explode_bomb();

    if (steps++ > 999)
      explode_bomb();

    uint16_t inst = program[vm.pc++];

    // [15:8] 有符号立即数 | [7:6] d | [5:4] s2 | [3:0] 操作码
    int op = inst & 0xf;
    int d = (inst >> 6) & 3;
    int s2 = (inst >> 4) & 3;
    int imm = (int8_t)(inst >> 8);

    if ((size_t)op >= sizeof op_table / sizeof op_table[0])
      explode_bomb();

    op_table[op](&vm, d, s2, imm);
  }
}

int main(void) {
  char line[256];
  if (!fgets(line, sizeof line, stdin))
    return EXIT_FAILURE;

  phase_8(line);
  puts("Phase 8 defused.");
  return EXIT_SUCCESS;
}
