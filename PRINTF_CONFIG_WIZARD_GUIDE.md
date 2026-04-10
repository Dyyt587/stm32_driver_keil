# STM32 Printf Configuration Wizard - 使用指南

## 概述

**Printf配置向导**是一个交互式Python脚本，允许用户通过简单的菜单来选择：
- ✓ STM32系列（F4/H7/L4/G4/F1/F0）
- ✓ UART号（USART1-8，取决于系列）
- ✓ 自动初始化选项
- ✓ 调试输出选项
- ✓ 自定义超时时间

运行向导后，自动生成 `hal_printf_config.h` 文件，**无需手动编辑**，**无需复选框**。

---

## 🚀 快速使用

### 运行配置向导

```bash
python hal_printf_config_wizard.py
```

或在Windows上：

```cmd
python.exe hal_printf_config_wizard.py
```

### 交互流程

```
═════════════════════════════════════════════════════════════════════
                 STM32 Printf Configuration Wizard
═════════════════════════════════════════════════════════════════════

📦 Step 1: Select your STM32 Series

  1. STM32F4 Series (F407, F405, F417, F429, etc.)
  2. STM32H7 Series (H743, H745, H747, H757, etc.)
  3. STM32L4 Series (L476, L496, L4R5, etc.)
  4. STM32G4 Series (G474, G484, G491, etc.)
  5. STM32F1 Series (F103, F107, etc.)
  6. STM32F0 Series (F030, F042, F051, etc.)

选择 (1-6): 1
✓ Selected: STM32F4xx
```

---

## 📋 详细步骤

### Step 1: 选择STM32系列

输入对应的数字：

| 选项 | 系列 | 支持的UART |
|------|------|-----------|
| 1 | STM32F4xx | USART1-6, UART4-5 |
| 2 | STM32H7xx | USART1-6, UART7-8 |
| 3 | STM32L4xx | USART1-3 |
| 4 | STM32G4xx | USART1-3 |
| 5 | STM32F1xx | USART1-3 |
| 6 | STM32F0xx | USART1-2 |

**示例：**
```
选择 (1-6): 1
✓ Selected: STM32F4xx
```

---

### Step 2: 选择UART号

根据系列选择可用的UART：

```
🔌 Step 2: Select your UART/USART

  1. USART1
  2. USART2
  3. USART3
  4. UART4
  5. UART5
  6. USART6

选择 (1-6): 1
✓ Selected: USART1
```

---

### Step 3: 附加选项

#### 3.1 自动初始化

是否启用自动初始化（在启动时自动调用 `hal_printf_init_auto()`）：

```
⚙️ Step 3: Additional Options

  Enable Auto-Initialization?
    Automatically calls hal_printf_init_auto() on startup
  (y/n, default: n): n
  ✗ Auto-initialization disabled
```

#### 3.2 调试输出

是否启用调试输出（打印配置信息）：

```
  Enable Debug Output?
    Prints configuration info during initialization
  (y/n, default: n): n
  ✗ Debug output disabled
```

#### 3.3 超时时间

自定义UART发送超时时间（毫秒）：

```
  UART Transmit Timeout (milliseconds)?
  (default: 1000): 1000
  ✓ Timeout set to 1000 ms
```

---

### 结果

完成后，向导会显示汇总信息：

```
═════════════════════════════════════════════════════════════════════
📋 Configuration Summary:
═════════════════════════════════════════════════════════════════════
  STM32 Series: STM32F4xx
  UART Device:  USART1
  Timeout:      1000 ms
  Auto-Init:    ✗ Disabled
  Debug Output: ✗ Disabled
═════════════════════════════════════════════════════════════════════

📚 Next Steps:
  1. Include hal_printf_config.h in your main.c
  2. Include hal_printf.h in your main.c
  3. Initialize UART: MX_USART1_UART_Init()
  4. Call: hal_printf_init_auto()
  5. Start using printf()!

✨ Configuration wizard completed successfully!
═════════════════════════════════════════════════════════════════════
```

---

## 📝 生成的配置文件示例

### STM32F4 + USART1

生成的 `hal_printf_config.h`：

```c
/**
  * @file    hal_printf_config.h
  * @brief   Auto-Generated Printf Configuration for STM32
  */

#ifndef __HAL_PRINTF_CONFIG_H
#define __HAL_PRINTF_CONFIG_H

/* STM32 Series Selection */
#define HAL_PRINTF_STM32F4xx

/* UART Selection */
#define HAL_PRINTF_USE_USART1

/* Timeout Configuration */
#define HAL_PRINTF_TIMEOUT (1000U)

/* Optional Features */
/* #define HAL_PRINTF_AUTO_INIT */
/* #define HAL_PRINTF_DEBUG_ENABLE */

/* ... (rest of file) ... */
```

---

## 🔄 支持的场景

### 场景1: STM32F4 + USART1（最常见）

```
选择STM32系列: 1 (STM32F4)
选择UART: 1 (USART1)
自动初始化: n
调试输出: n
超时: 1000
```

### 场景2: STM32H7 + USART3（带调试）

```
选择STM32系列: 2 (STM32H7)
选择UART: 3 (USART3)
自动初始化: y
调试输出: y
超时: 2000
```

### 场景3: STM32L4 + UART4（带自动初始化）

```
选择STM32系列: 3 (STM32L4)
选择UART: 4 (UART4)
自动初始化: y
调试输出: n
超时: 1000
```

---

## 💡 使用流程

### 完整集成步骤

1. **运行向导**
   ```bash
   python hal_printf_config_wizard.py
   ```

2. **按提示选择**
   - 选择STM32系列
   - 选择UART号
   - 选择可选项

3. **配置文件自动生成** ✓
   - `hal_printf_config.h` 已创建
   - 无需手动编辑

4. **在项目中使用**
   ```c
   #include "hal_printf_config.h"
   #include "hal_printf.h"
   #include <stdio.h>
   
   int main(void) {
       MX_USART1_UART_Init();
       hal_printf_init_auto();
       printf("Hello!\r\n");
   }
   ```

---

## 🐛 常见问题

### Q: 如何修改已生成的配置？

**A:** 重新运行向导，选择新的配置即可：
```bash
python hal_printf_config_wizard.py
```

### Q: 可以手动编辑hal_printf_config.h吗？

**A:** 可以。向导生成的文件结构清晰，注释完善。如果您不想再运行向导，可以直接编辑。

### Q: 自动初始化是什么意思？

**A:** 启用自动初始化后，库会在启动时自动调用 `hal_printf_init_auto()`。这样您不需要在main()中手动调用。

### Q: 调试输出会输出什么？

**A:** 启用调试输出后，printf会在初始化时打印配置信息：
```
=== Printf Initialized ===
```

### Q: 超时时间的含义？

**A:** UART发送单个字符时的最大等待时间（毫秒）。默认1000ms通常足够。

---

## 🔧 进阶用法

### 批量配置脚本

如果您需要为多个项目配置，可以创建脚本调用向导：

```bash
# configure_all.bat
python hal_printf_config_wizard.py
```

### 环境变量配置（可选）

如果不想交互式输入，可以通过环境变量预设：

```bash
# 设置环境变量后运行
set HAL_PRINTF_SERIES=1
set HAL_PRINTF_UART=1
python hal_printf_config_wizard.py
```

---

## 📦 Pack中的位置

配置向导包含在Pack中：

```
STM32Community.STM32_DRIVE_KEIL.1.1.0.pack
├── hal_printf_config_wizard.py     ← 配置向导
├── hal_printf_config.h             ← 配置文件（由向导生成）
├── hal_printf.h                    ← Printf库
├── hal_printf.c
└── ... (其他文件)
```

---

## ✨ 总结

**配置向导的优处：**
- ✓ 无需手动编辑复杂的配置文件
- ✓ 交互式菜单，清晰易懂
- ✓ 支持所有6个STM32系列
- ✓ 自动验证配置有效性
- ✓ 生成即用的配置文件
- ✓ 可随时重新配置

**使用体验：**
- 运行向导 → 选择菜单 → 生成配置 → 完成！
- 只需3-5分钟即可完成初始化

---

**现在您可以通过简单的向导轻松配置printf！** 🎉

