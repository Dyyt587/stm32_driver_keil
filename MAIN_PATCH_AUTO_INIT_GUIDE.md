/**
  ******************************************************************************
  * @file    MAIN_PATCH_AUTO_INIT_GUIDE.md
  * @brief   Main Function Patch with Auto-Initialization Setup Guide
  * @details Complete guide for using main() function patching with automatic
  *          printf initialization in STM32 projects
  ******************************************************************************
  */

# Printf Main Function Patch - 自动初始化完整指南

## 概述 (Overview)

当您选择"Auto-Detection"和"Main-Patch"组件后，printf 将在您的 main() 函数之前自动初始化。无需手动调用任何初始化函数,printf 在 main() 运行时已经可以使用。

**Three initialization methods available:**

| Method | Setup | Auto-Init | Compiler Support |
|--------|-------|-----------|------------------|
| Main Patch | --wrap=main | ✓ Full | All (via linker) |
| Constructor | Define macro | ✓ Yes | GCC/AC6/LLVM |
| Manual | 1 line call | ✗ No | All |

---

## 快速开始 (Quick Start) - 3 Steps

### Step 1: 安装组件 (Install Components)

In Keil MDK:
1. Open **Device Database → Manage Packs**
2. Search for: **STM32Community.STM32_DRIVE_KEIL**
3. Install the latest version
4. Create **New Project** and select your STM32 device

### Step 2: 添加组件到项目 (Add Components to Project)

1. In Keil, **Project → Manage Project Items → Components**
2. Check **Utilities → Printf → Auto-Detection**
3. Check **Utilities → Printf → Main-Patch**
4. Click **OK**

### Step 3: 配置链接器 (Configure Linker)

1. Right-click project → **Options for Target**
2. Go to **Linker** tab
3. In **Misc controls** field, add: `--wrap=main`
4. Click **OK** and **Rebuild All**

**Done!** Printf 现在会在 main() 之前自动初始化。

---

## 使用示例 (Usage Example)

### Minimal Example - 无需任何初始化代码

```c
#include "main.h"
#include "stm32f4xx_hal.h"
#include "hal_printf_config_auto.h"  // Auto-detection config
#include "hal_printf.h"               // Printf support

// 假设您已通过 CubeMX 生成了这个函数
extern void MX_USART1_UART_Init(void);

int main(void)
{
    // 初始化 USART1 (CubeMX 生成或自己写)
    MX_USART1_UART_Init();
    
    // *** printf 现在已经可以使用! ***
    // 无需手动调用 hal_printf_init_auto()
    
    printf("Hello STM32!\r\n");              // ✓ 有效
    printf("4 + 5 = %d\r\n", 4 + 5);       // ✓ 有效
    printf("Pi ≈ %.2f\r\n", 3.14159);      // ✓ 有效
    
    while(1);
    return 0;
}
```

### Advanced Example - 使用调试输出

```c
#include "main.h"
#include "stm32f4xx_hal.h"
#include "hal_printf_config_auto.h"  // Set: HAL_PRINTF_DEBUG_ENABLE
#include "hal_printf.h"

extern void MX_USART1_UART_Init(void);

int main(void)
{
    // 初始化 USART1
    MX_USART1_UART_Init();
    
    // Printf 会自动初始化,并打印初始化信息
    printf("=== Application Started ===\r\n");
    printf("Build: %s %s\r\n", __DATE__, __TIME__);
    printf("Device: %s\r\n", HAL_PRINTF_SERIES_NAME);
    
    // 您的代码...
    HAL_Delay(1000);
    printf("1 second passed\r\n");
    
    while(1);
    return 0;
}
```

---

## 详细配置 (Detailed Configuration)

### 选择串口 (Select UART)

修改 `hal_printf_config_auto.h`:

```c
// 修改这一行来选择串口:
#ifndef HAL_PRINTF_AUTO_USE_UART
    #define HAL_PRINTF_AUTO_USE_UART    1  // 改成 2, 3, 4... 根据需要
#endif
```

**Supported UARTs:**
- F4/H7: UART 1-8
- L4/G4: UART 1-3  
- F1: UART 1-3
- F0: UART 1-2

### 启用调试信息 (Enable Debug Messages)

修改 `hal_printf_config_auto.h`:

```c
// 取消注释启用调试输出:
#define HAL_PRINTF_DEBUG_ENABLE
```

输出示例:
```
====================================
Printf initialized successfully
UART: STM32F4xx (Auto-detected)
====================================
```

---

## Keil MDK 配置详解 (Keil MDK Configuration)

### 方法 1: 直接配置 (Direct Configuration)

**Step 1: 打开链接器设置**
- Right-click Project → Options for Target
- Click **Linker** tab

**Step 2: 添加 --wrap=main**
- 在 **Misc controls** 字段中输入: `--wrap=main`

```
Misc controls: --wrap=main --strict --summary_stderr --info summarysizes --info totals --info unused
```

**Step 3: 应用设置**
- Click **OK**
- Project → Rebuild All

### 方法 2: 通过项目文件 (Via Project File)

在 `.uvprojx` 文件中:

```xml
<TargetInfo name="STM32F407VG">
  <TargetOption>
    <TargetCommonOption>
      ...
    </TargetCommonOption>
    <LDscr>
      <LinkerFlags value="--wrap=main"/>
    </LDscr>
  </TargetOption>
</TargetInfo>
```

---

## STM32CubeIDE 配置 (STM32CubeIDE Setup)

如果您使用 STM32CubeIDE 而不是 Keil:

1. Right-click **Project → Properties**
2. Go to **C/C++ Build → Settings**
3. Go to **MCU C Linker → Miscellaneous**
4. In **Other linker flags**, add: `-Wl,--wrap=main`
5. Click **Apply and Close**
6. **Project → Build All**

---

## 故障排除 (Troubleshooting)

### Issue 1: Printf 输出为乱码或无输出

**Cause:** UART 波特率不匹配或 GPIO 配置错误

**Solution:**
1. 确认终端波特率为 115200 (most common)
2. 检查 UART GPIO 在 CubeMX 中是否已正确配置
3. 验证 STM32 的时钟配置正确
4. 启用 HAL_PRINTF_DEBUG_ENABLE 查看初始化信息

### Issue 2: 编译错误 "undefined reference to `__wrap_main`"

**Cause:** 1. hal_printf_main_patch.c 未添加到项目
2. 链接器 --wrap=main 配置缺失

**Solution:**
1. 确保 `hal_printf_main_patch.c` 在项目中
2. 确认 `--wrap=main` 在 Linker → Misc controls
3. Clean 项目并重新编译

### Issue 3: Cannot call printf from interrupt handlers

**Cause:** Printf 使用阻塞式传输

**Solution:**
```c
// 在中断中使用不同的方法:
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    // ✗ 不要在中断中调用 printf()
    // printf("Interrupt fired\r\n");  // BAD!
    
    // ✓ 改用全局标志
    static volatile uint8_t interrupt_flag = 0;
    interrupt_flag = 1;
}

int main()
{
    MX_USART1_UART_Init();
    
    while(1) {
        if (interrupt_flag) {
            printf("Interrupt was triggered\r\n");
            interrupt_flag = 0;
        }
    }
}
```

### Issue 4: 初始化时间太长

**Cause:** UART 初始化或 printf 设置耗时太长

**Solution:**
- 使用 HAL 的快速初始化
- 确保系统时钟已在启动代码中配置

---

## 三种初始化方法对比 (Comparison of Three Methods)

### 1. Main Patch (推荐 / Recommended)

**优点:**
- ✓ 自动初始化,无需任何代码修改
- ✓ 在 main() 之前运行
- ✓ 支持所有编译器和 IDE

**缺点:**
- ✗ 需要配置链接器标志
- ✗ 可能与某些库冲突

**使用:**
```
Keil: Linker → Misc controls: --wrap=main
```

### 2. Constructor (简单 / Simplest)

**优点:**
- ✓ 无需链接器配置
- ✓ 代码只需一个宏定义
- ✓ 自动初始化

**缺点:**
- ✗ 仅支持 GCC/LLVM/AC6
- ✗ IAR Embedded Workbench 不支持

**使用:**
```c
// 在项目中定义:
#define HAL_PRINTF_USE_CONSTRUCTOR
#include "hal_printf_main_patch.h"
```

### 3. Manual (灵活 / Most Flexible)

**优点:**
- ✓ 支持所有编译器
- ✓ 您完全控制初始化时刻

**缺点:**
- ✗ 需在 main() 中手动调用一行代码
- ✗ 如果忘记调用会导致错误

**使用:**
```c
int main()
{
    MX_USART1_UART_Init();
    hal_printf_init_if_needed();  // 手动初始化
    printf("Hello\r\n");
    return 0;
}
```

---

## UART 编号与物理连接 (UART Mapping)

### STM32F407VG 示例

| UART | TX Pin | RX Pin | CubeMX | Config |
|------|--------|--------|--------|--------|
| UART1 | PA9 | PA10 | USART1 | `#define HAL_PRINTF_AUTO_USE_UART 1` |
| UART2 | PA2 | PA3 | USART2 | `#define HAL_PRINTF_AUTO_USE_UART 2` |
| UART3 | PB10 | PB11 | USART3 | `#define HAL_PRINTF_AUTO_USE_UART 3` |

**Verify in CubeMX:**
1. 打开 `.ioc` 文件
2. 在 Pinout 标签中搜索 UART
3. 确认 TX/RX 引脚已分配
4. 检查标签显示 "USART1_TX"、"USART1_RX" 等

---

## 性能考虑 (Performance Considerations)

### Printf 阻塞行为

```c
int main()
{
    MX_USART1_UART_Init();
    
    // ⚠ Warning: printf() 是阻塞的 (blocking)
    // 每个字符传输 ~87 µs @ 115200 baud
    
    printf("Test message\r\n");  // 约阻塞 1 ms
    
    // 对实时应用可能有影响
    HAL_Delay(1000);  // 例如: 游戏循环中不要使用
}
```

### 最小化 Printf 开销

```c
#include <stdio.h>

int main()
{
    MX_USART1_UART_Init();
    
    // ✓ 好: 缓冲多条消息
    char buffer[256];
    snprintf(buffer, sizeof(buffer), 
             "Value: %d, Float: %.2f\r\n", 
             sensor_value, sensor_float);
    printf("%s", buffer);  // 一次调用
    
    return 0;
}
```

---

## 高级用法 (Advanced Usage)

### 使用 Hook 函数进行自定义初始化

在 hal_printf_config_auto.h 中定义 weak 函数:

```c
// 您可以重写这些函数:
void hal_printf_pre_init_hook(void)
{
    // Printf 初始化前调用
    LED_ON;  // 点亮指示灯
}

void hal_printf_post_init_hook(void)
{
    // Printf 初始化后调用
    printf("Printf ready!\r\n");
    LED_OFF;
}
```

### 条件编译

```c
#ifdef DEBUG
    #define HAL_PRINTF_DEBUG_ENABLE
    #include "hal_printf_config_auto.h"
#else
    // 发布版本禁用 printf
    #define printf(...)  // 空宏
#endif
```

---

## 完整工作流 (Complete Workflow)

1. **创建项目**
   - Keil → New Project
   - 选择 STM32 设备 (例如 STM32F407VG)

2. **添加组件**
   - Project → Manage Project Items
   - ✓ Utilities → Printf → Auto-Detection
   - ✓ Utilities → Printf → Main-Patch
   - ✓ Device → Board Support (optional)

3. **配置 CubeMX**
   - 打开 `.ioc` 文件
   - 配置 UART1 (或您选择的 UART)
   - Generate code

4. **配置链接器**
   - Project → Options for Target → Linker
   - Misc controls: `--wrap=main`

5. **编写应用代码** (main.c)
   ```c
   #include "main.h"
   #include "stm32f4xx_hal.h"
   #include "hal_printf_config_auto.h"
   #include "hal_printf.h"
   
   int main(void)
   {
       MX_USART1_UART_Init();
       printf("Hello STM32!\r\n");
       while(1);
   }
   ```

6. **编译和运行**
   - Project → Rebuild All
   - Download to device
   - 打开终端 (Speed: 115200)
   - 看到输出: "Hello STM32!"

---

## 支持的 IDE (Supported IDEs)

| IDE | Support | Configuration |
|-----|---------|----------------|
| Keil MDK | ✓ Full | Misc controls: --wrap=main |
| STM32CubeIDE | ✓ Full | Other linker flags: -Wl,--wrap=main |
| MCUXpresso | ✓ Full | Linker flags: -Wl,--wrap=main |
| IAR Workbench | ~ Partial | Use Constructor method instead |
| SEGGER ES | ✓ Full | Project settings → Linker |
| SW4STM32 | ✓ Full | Linker settings: -Wl,--wrap=main |

---

## 常见问题 (FAQ)

**Q: Printf 默认使用哪个 UART?**
A: 默认 UART1。修改 `#define HAL_PRINTF_AUTO_USE_UART` 改变设置。

**Q: 可以同时使用多个 UART 吗?**
A: Printf 只能用一个 UART。其他 UART 可通过 HAL 函数独立使用。

**Q: 在启动代码中能使用 printf 吗?**
A: 不能,需要先初始化 UART。Printf 在 main() 中才可用。

**Q: 如何禁用 printf 以减小代码大小?**
A: 定义 `#define printf(...)` 空宏,或使用条件编译。

**Q: 浮点数精度 (%.2f) 正常吗?**
A: 是的,支持标准 printf 格式。确保链接器包含浮点库。

---

## 技术参考 (Technical Reference)

### Main Patch 工作原理

```
正常流程 (Normal):
Reset → SystemInit() → main() → User Code
                       ↑
                    您的代码

带 Main Patch 流程 (With --wrap=main):
Reset → SystemInit() → __wrap_main() → {
                                          hal_printf_init_auto();
                                          return __real_main();
                                       }
                                       ↑
                                     您的 main()
```

### 链接器符号

- `__real_main`: 您的原始 main() 函数 (由链接器重命名)
- `__wrap_main`: 替代 main() 的包装函数 (在 hal_printf_main_patch.c 中)
- 链接器标志 `--wrap=main` 指示链接器执行此替换

---

## 许可证 (License)

这个库根据 LICENSE 文件中的条款发布。

---

**最后更新: 2026-04-11**

如有问题或建议,请联系 STM32Community 维护者。
