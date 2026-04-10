# 🚀 STM32 Printf 自动配置 - 超快速参考

## 最快集成方式 (1分钟)

### 1️⃣ 编辑配置文件 `hal_printf_config.h`

```c
// 选择您的 STM32 系列（取消注释一个）
#define HAL_PRINTF_STM32F4xx       // ← STM32F4 系列
// #define HAL_PRINTF_STM32H7xx
// #define HAL_PRINTF_STM32L4xx
// 等等...

// 选择您要使用的 UART（取消注释一个）
#define HAL_PRINTF_USE_USART1      // ← USART1
// #define HAL_PRINTF_USE_USART2
// #define HAL_PRINTF_USE_USART3
// 等等...
```

### 2️⃣ 在 `main.c` 中初始化

```c
#include "hal_printf_config.h"     // 新增
#include "hal_printf.h"
#include <stdio.h>

int main(void) {
    HAL_Init();
    SystemClock_Config();
    
    MX_USART1_UART_Init();         // 第1步：初始化 UART
    hal_printf_init_auto();         // 第2步：一行代码启用 printf
    
    printf("Hello STM32!\r\n");     // 使用 printf
}
```

**就这么简单！** ✓

---

## 📋 支持的 STM32 系列和 UART

```
系列      宏定义                UART 支持
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
F4       HAL_PRINTF_STM32F4xx    USART1-6, UART4-5
H7       HAL_PRINTF_STM32H7xx    USART1-6, UART7-8
L4       HAL_PRINTF_STM32L4xx    USART1-3
G4       HAL_PRINTF_STM32G4xx    USART1-3
F1       HAL_PRINTF_STM32F1xx    USART1-3
F0       HAL_PRINTF_STM32F0xx    USART1-2
```

---

## 🎯 API 参考

### `hal_printf_init_auto()`
自动初始化 printf 到配置文件中指定的 UART
```c
if (hal_printf_init_auto() != 0) {
    // 错误处理
}
```

### `hal_printf_print_config()`  
打印配置信息（用于调试）
```c
hal_printf_print_config();
// 输出:
// === Printf Configuration ===
// UART: USART1
// Baud: 115200
// ...
```

---

## 🐛 故障排除

| 问题 | 解决方案 |
|------|---------|
| 没有输出 | 1. 检查 `hal_printf_config.h` 中是否选了正确的系列和 UART<br>2. 确认 `MX_USARTx_UART_Init()` 被先调用 |
| 编译错误 | 1. 检查 STM32 HAL 库是否正确添加到项目<br>2. 检查 include 路径 |
| 找不到 huart1 | 确认 CubeMX 生成的 main.c 中有 `extern UART_HandleTypeDef huart1` |

---

## 💡 使用示例

```c
int count = 0;
while (1) {
    printf("Counter: %d\r\n", count++);
    printf("Hex: 0x%X, Float: %.2f\r\n", count * 256, 3.14);
    HAL_Delay(1000);
}
```

---

## 📚 详细指南

查看 `PRINTF_AUTO_CONFIG_GUIDE.md` 获取完整的配置和故障排除信息

---

## ⚡ 对比旧方式

| 项目 | 旧方式 | 新方式 |
|------|--------|--------|
| 配置 | 编写回调函数 | 编辑配置文件 |
| 代码 | 5-10 行 | **1 行** |
| 易用性 | 中等 | **1分钟快速** |
| 出错率 | 高（手写代码） | 低（预定义选项） |

---

**记住：** 只需选择系列和UART，然后调用 `hal_printf_init_auto()`！ 🎉

