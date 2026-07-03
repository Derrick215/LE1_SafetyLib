# YTM32B1LE0 → YTM32B1LE1 功能安全测试移植差异说明

## 概述

本文档记录了将功能安全测试套件从 **YTM32B1LE0** 芯片移植到 **YTM32B1LE1** 芯片过程中，两颗芯片之间的关键硬件差异及代码适配方式。

两颗芯片内核相同（Cortex-M0+），Flash 和 RAM 容量相同，但在外设架构上存在差异。

---

## 芯片硬件差异总结

| 外设 | LE0 | LE1 | 影响模块 |
|------|-----|-----|----------|
| CMU (时钟监测单元) | 集成在 SCU 内部 | 独立外设 CMU0 (基地址 0x40078000) | **clktst** |
| CRC | `CRC_BASE` 宏 | `CRC0_BASE` 宏 (基地址相同: 0x40032000) | **crctst** |
| EFM ECC 注入 | `EFM->CTRL` bit 7 (FDBERR) | `EFM->ERR_INJECT_CTRL` bits 30-31 | **ecctst** |
| EFM ECC 错误地址 | `EFM->RESERVED_10` | `EFM->ECCERR_ADDR` | **ecctst**, **flstst** |
| EMU (错误监测单元) | `EMU` 外设宏 | `EMU0` 外设宏 (基地址: 0x40018000) | **ecctst** |
| 芯片头文件 | `YTM32B1LE0.h` | `YTM32B1LE1.h` (通过 `device_registers.h` 自动选择) | **全部** |

---

## 已移植模块差异详解

### 1. stktst (堆栈溢出检测)

**差异：无**

堆栈检测通过检查栈顶 watermark 实现，不依赖特定外设，LE0/LE1 通用，无需任何代码修改。

---

### 2. clktst (时钟监测单元测试)

**差异：大 — CMU 外设架构完全不同**

#### 硬件差异

| 项目 | LE0 | LE1 |
|------|-----|-----|
| CMU 位置 | SCU 外设内部 | 独立 CMU0 外设 |
| 控制寄存器 | `SCU->CMU_CTRL` | `CMU0->CTRL` |
| 状态寄存器 | `SCU->CMUSTS` | `CMU0->STS` |
| 通道数宏 | `SCU_CMUCMP_COUNT` | `CMU_CMP_COUNT` |
| 头文件 | `scu_hw_access.h` (CMU 函数由 `FEATURE_SOC_HAS_SEPARATE_CMU_AND_CLKOUT == 0` 控制) | `cmu_hw_access.h` |
| 访问函数 | `SCU_SetCmuChEnable(SCU, ...)` | `CMU_SetChEnable(CMU0, ...)` |
|  | `SCU_SetCmuChCompHigh(SCU, ...)` | `CMU_SetChCmpHigh(CMU0, ...)` |
|  | `SCU_SetCmuChCompLow(SCU, ...)` | `CMU_SetChCmpLow(CMU0, ...)` |

#### 代码修改量：22处

clktst.c 中所有 CMU 寄存器访问均需替换：

```c
// LE0 (原始)
#include "scu_hw_access.h"
SCU->CMU_CTRL |= ...
SCU_SetCmuChEnable(SCU, ch, true);
SCU_CMUCMP_COUNT

// LE1 (移植后)
#include "cmu_hw_access.h"
CMU0->CTRL |= ...
CMU_SetChEnable(CMU0, ch, true);
CMU_CMP_COUNT
```

---

### 3. crctst (CRC 测试)

**差异：小 — 仅宏名不同**

#### 硬件差异

CRC 外设 IP 在两颗芯片上完全相同（基地址均为 0x40032000），差异仅在于寄存器宏命名：

| 项目 | LE0 | LE1 |
|------|-----|-----|
| 基地址宏 | `CRC_BASE` | `CRC0_BASE` |
| 外设实例化名 | `CRC` | `CRC0` |

#### 代码修改量：2处

1. 芯片头文件引用：
   ```c
   // LE0 (原始)
   #include "YTM32B1LE0.h"
   // LE1 (移植后)
   #include "device_registers.h"
   ```

2. 基地址宏：
   ```c
   // LE0 (原始)
   #define CRC0_BASE_ADDR32  ((uint32_t)CRC_BASE)
   // LE1 (移植后)
   #define CRC0_BASE_ADDR32  ((uint32_t)CRC0_BASE)
   ```

---

### 4. ecctst (ECC 测试)

**差异：中 — EFM ECC 注入机制 + EMU 外设命名不同**

#### 硬件差异

ECC 测试涉及两个子模块：

**Flash ECC (ecctst_fls.c)：**

| 功能 | LE0 | LE1 |
|------|-----|-----|
| 强制 2-bit ECC 错误 | `EFM->CTRL \|= EFM_CTRL_FDBERR_MASK` (bit 7) | `EFM->ERR_INJECT_CTRL = EFM_ERR_INJECT_CTRL_ECCERR_INJ_EN(3U)` |
| 清除注入 | `EFM->CTRL &= ~EFM_CTRL_FDBERR_MASK` | `EFM->ERR_INJECT_CTRL = 0x00000000U` |
| 读取 ECC 错误地址 | `EFM->RESERVED_10` | `EFM->ECCERR_ADDR` |

> LE1 使用 `ERR_INJECT_CTRL` 寄存器替代 LE0 的 `FDBERR` 位，支持注入 1-bit (值=1/2) 或 2-bit (值=3) ECC 错误；LE0 只能注入 2-bit。

**RAM ECC (ecctst_ram.c)：**

| 项目 | LE0 | LE1 |
|------|-----|-----|
| 外设实例 | `EMU` | `EMU0` |
| 中断号 | `EMU_IRQn` | `EMU0_IRQn` |

> EMU 寄存器 IP 完全相同（基地址 0x40018000），仅外设宏名和中断名不同。寄存器位域定义一致。

#### 代码修改量

| 文件 | 修改量 | 说明 |
|------|--------|------|
| `ecctst_fls.c` | 3处 | EFM ECC 注入、清除、错误地址读取 |
| `ecctst_ram.c` | 所有 `EMU->` + `EMU_IRQn` | 全局替换为 `EMU0->` 和 `EMU0_IRQn` |
| `ecctst.c` | 0处 | 无需修改 |
| 头文件 (4个) | 0处 | 无需修改 |
| 板级配置 (3个) | 0处 | 无需修改 |
| 应用文件 (2个) | 0处 | 无需修改 |

```c
// ecctst_fls.c — LE0 (原始)
EFM->CTRL |= EFM_CTRL_FDBERR_MASK;
EFM->CTRL &= ~EFM_CTRL_FDBERR_MASK;
return (FlsEcc_AddressType)EFM->RESERVED_10;

// ecctst_fls.c — LE1 (移植后)
EFM->ERR_INJECT_CTRL = EFM_ERR_INJECT_CTRL_ECCERR_INJ_EN(3U);
EFM->ERR_INJECT_CTRL = 0x00000000U;
return (FlsEcc_AddressType)EFM->ECCERR_ADDR;

// ecctst_ram.c — LE0 (原始)
EMU->EICHCR = 0x00000001U;
INT_SYS_InstallHandler(EMU_IRQn, ...);

// ecctst_ram.c — LE1 (移植后)
EMU0->EICHCR = 0x00000001U;
INT_SYS_InstallHandler(EMU0_IRQn, ...);
```

---

### 5. flstst (Flash CRC 完整性测试)

**差异：极小 — 仅 1 处寄存器名不同**

#### 硬件差异

flstst 通过 CRC 校验 Flash 数据完整性，并监控 EFM ECC 错误标志。核心逻辑使用 SDK 驱动（CRC_DRV、FLASH_DRV、pTMR_DRV），仅一处直接访问寄存器：

| 功能 | LE0 | LE1 |
|------|-----|-----|
| 读取 ECC 错误地址 | `EFM->RESERVED_10` | `EFM->ECCERR_ADDR` |

#### 代码修改量：1处

```c
// flstst.c — LE0 (原始)
return (EFM->RESERVED_10);

// flstst.c — LE1 (移植后)
return (EFM->ECCERR_ADDR);
```

> 其余所有文件（头文件、配置、应用层）均无需修改，直接复制即可。

---

### 6. ramtst (RAM March 测试)

**差异：无**

RAM 测试通过汇编实现的 March 算法遍历 SRAM 全地址空间，写入测试模式并回读验证。所有操作纯 CPU/汇编层面，不依赖任何特定外设：

- **RCU 寄存器** `RCU->RSSR` / `RCU_RSSR_POR_BOR_MASK`：LE0/LE1 完全一致
- **SRAM 地址范围** 0x20000000–0x20003FFF (16KB)：LE0/LE1 相同
- **汇编指令** 全部为标准 Thumb 指令（`ADD`, `LSL`, `LDR`, `STR`, `CMP` 等）
- **宏定义** `.global`, `.section`, `.type` 等链接器指令通用

所有文件（包括 `ramtst_asm.S`）可直接复制，无需任何修改。

---

## 通用移植规则

### 规则 1：始终使用 `device_registers.h`

不要硬编码芯片头文件名。`device_registers.h` 根据 CMake 定义的 `CPU_YTM32B1LE1` 自动选择正确的芯片头文件。

```c
// 正确
#include "device_registers.h"
// 错误
#include "YTM32B1LE0.h"
```

### 规则 2：构建系统文件分层

| 构建目标 | 添加内容 |
|----------|----------|
| `CMakeLists.txt` (主工程) | 中间件源码 (`src/`)，中间件 include (`inc/`) |
| `GENERATED_CONFIG_TARGET.cmake` | 板级配置文件 (`board/xxx_config.c`)，中间件 include |

### 规则 3：板级配置文件放入 GENERATED_CONFIG_TARGET

`xxx_config.c` 文件应在 `GENERATED_CONFIG_TARGET.cmake` 的 `sources` 中注册，不要在 `CMakeLists.txt` USER CODE 中重复添加。

---

## 待移植模块的已知差异

*（暂无，后续模块移植时补充）*

---

## 文件对照表

| LE0 源文件 (参考) | LE1 目标文件 | 需要修改 |
|-------------------|-------------|----------|
| `middleware/SafLib/src/stktst/StkTst.c` | 同 | 否 |
| `middleware/SafLib/src/clktst/clktst.c` | 同 | 是 (22处) |
| `middleware/SafLib/src/crctst/crctst.c` | 同 | 是 (2处) |
| `middleware/SafLib/src/ecctst/ecctst.c` | 同 | 否 |
| `middleware/SafLib/src/ecctst/ecctst_fls.c` | 同 | 是 (3处) |
| `middleware/SafLib/src/ecctst/ecctst_ram.c` | 同 | 是 (`EMU`→`EMU0`/`EMU0_IRQn`) |
| `board/clktst_config.c` | 同 | 是 (宏名) |
| `board/crctst_config.c` | 同 | 否 |
| `board/ecctst_config.c` | 同 | 否 |
| `middleware/SafLib/src/flstst/flstst.c` | 同 | 是 (1处) |
| `board/flstst_config.c` | 同 | 否 |
| `middleware/SafLib/src/ramtst/ramtst.c` | 同 | 否 |
| `middleware/SafLib/src/ramtst/ramtst_asm.S` | 同 | 否 |
| `board/ramtst_config.h` / `_defines.h` | 同 | 否 |
| `app/main.c` | 同 | 是 (添加 Init/MainFunction 调用) |
| `CMakeLists.txt` | 同 | 是 (添加源文件和 include) |
| `cmake/targets/GENERATED_CONFIG_TARGET.cmake` | 同 | 是 (添加源和 include) |

---

*文档生成日期: 2026-07-02*
