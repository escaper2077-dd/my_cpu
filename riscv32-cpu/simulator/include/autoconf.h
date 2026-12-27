#ifndef __NPC_AUTOCONF_H__
#define __NPC_AUTOCONF_H__

/* 教学用静态配置：不依赖 menuconfig。CSR 未接线，DiffTest 仍打开以便对拍 GPR/PC。 */

#define CONFIG_ISA "riscv32"
#define CONFIG_ISA_riscv 1
#define CONFIG_RISCV32 1

#define CONFIG_MBASE 0x80000000
#define CONFIG_MSIZE 0x8000000
#define CONFIG_PC_RESET_OFFSET 0x0

#define CONFIG_DIFFTEST 1
#define CONFIG_INSTR_TRACE_START 0

#endif
