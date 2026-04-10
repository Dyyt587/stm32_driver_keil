# STM32 Driver Keil Pack - 安装指南

## 📦 Pack 文件信息

| 属性 | 值 |
|------|-----|
| **Pack 名称** | STM32Community.STM32_DRIVE_KEIL.1.1.0.pack |
| **位置** | `cmsis-pack/` 目录 |
| **文件大小** | 34.0 KB |
| **版本** | 1.1.0 (Production Release) |
| **生成日期** | 2026-04-11 |

## ✅ 包含内容

### 核心库文件
- ✓ `hal_printf.h` / `hal_printf.c` - Universal Printf 库
- ✓ `board_init.h` / `board_init.c` - 板卡初始化工具

### 文档
- ✓ `STM32_DRIVE_KEIL.pdsc` - Pack 描述文件（CMSIS-Pack 标准）
- ✓ `PRINTF_README.md` - Printf 库总览
- ✓ `HAL_PRINTF_GUIDE.md` - 详细集成指南
- ✓ `PRINTF_QUICK_REFERENCE.md` - 快速参考卡
- ✓ `PRINTF_COMPILER_GUIDE.md` - 编译器配置指南
- ✓ `README.md` - 项目文档

### 示例代码
- ✓ `Examples/printf_demo/printf_example.c` - Printf USART1 示例
- ✓ `Examples/printf_demo/README.md` - 示例说明

### 工具
- ✓ `gen_pack.bat` - Pack 生成脚本（Windows）
- ✓ `gen_pack.sh` - Pack 生成脚本（Linux/Mac）
- ✓ `generate_pack.py` - Pack 生成器（Python）

---

## 🔧 在 Keil MDK 中安装

### 方法 1: 手动复制（推荐）

1. **找到 Pack 文件**
   ```
   C:\Users\80520\Documents\GitHub\stm32_driver_keil\cmsis-pack\
   STM32Community.STM32_DRIVE_KEIL.1.1.0.pack
   ```

2. **复制到 Keil 安装目录**
   
   **Keil v5 标准安装位置：**
   ```
   C:\Keil_v5\ARM\PACK\
   ```
   
   **或其他可能的位置：**
   ```
   C:\Program Files\Keil\ARM\PACK\
   C:\Program Files (x86)\Keil\ARM\PACK\
   ```
   
   > 可在 Keil µVision 中找到正确路径：  
   > Menu → Edit → Preferences → Pack Installer → Show Pack Folder

3. **重启 Keil µVision**

4. **验证安装**
   ```
   Menu → Project → Manage → Pack Installer
   搜索 "STM32Community" 或 "STM32_DRIVE_KEIL"
   应该看到 version 1.1.0
   ```

---

### 方法 2: 在 Keil 中直接导入（如果支持）

1. 启动 Keil µVision
2. Menu → Project → Manage → Pack Installer
3. 右上角 → Import... (如果可用)
4. 选择 `STM32Community.STM32_DRIVE_KEIL.1.1.0.pack`
5. 点击导入

---

## 🎯 首次使用

### 创建新项目

1. **File → New uVision Project**

2. **选择设备**
   在 Device Database 中：
   ```
   Vendor: STM32Community
   Series: STM32F4xx (推荐) / STM32H7xx / STM32L4xx
   Device: STM32F407VG (或其他支持的设备)
   ```

3. **项目配置**
   - Target: ARM Compiler v6 / v5 (或 GCC)
   - Device options: 根据芯片选择

4. **添加 Printf 组件**
   在 Manage Project Items → Components 中：
   ```
   ✓ Utilities > Printf > Core (1.1.0)
   ```

5. **集成代码**
   
   在 main.c 中：
   ```c
   #include "stm32f4xx_hal.h"
   #include "hal_printf.h"
   #include <stdio.h>
   
   // USART 发送回调
   int printf_usart_putchar(uint8_t data, uint32_t timeout) {
       return HAL_UART_Transmit(&huart1, &data, 1, timeout) == HAL_OK ? 0 : -1;
   }
   
   int main(void) {
       HAL_Init();
       SystemClock_Config();
       MX_USART1_UART_Init();  // 必须先初始化 USART!
       
       hal_printf_init(printf_usart_putchar);  // 一行启用 printf
       
       printf("Hello STM32!\r\n");
       
       while(1);
       return 0;
   }
   ```

---

## 📋 设备支持清单

### STM32F4 系列 ✓
- STM32F407VG (1MB Flash, 192KB RAM)
- STM32F405RG (1MB Flash, 192KB RAM)
- STM32F417VG (1MB Flash, 192KB RAM)

### STM32H7 系列 ✓
- STM32H743ZI (2MB Flash, 512KB RAM)
- STM32H745ZI (2MB Flash, 512KB RAM)

### STM32L4 系列 ✓
- STM32L476RG (1MB Flash, 96KB RAM)

---

## 🖥️ 编译器支持

✓ **Arm Compiler 5** (armcc)  
✓ **Arm Compiler 6** (armclang)  
✓ **GCC ARM** (arm-none-eabi-gcc)  
✓ **IAR Embedded Workbench**

---

## 🐛 常见问题排查

### Q: Pack 在 Keil 中看不到
**A:** 
- 检查文件是否正确复制到 PACK 目录
- 确认 Pack 文件名完全匹配：`STM32Community.STM32_DRIVE_KEIL.1.1.0.pack`
- 重启 Keil µVision
- 检查 PDSC 文件是否在 Pack 内部

### Q: 无法编译 printf 例子
**A:**
- 确保 USART1 已正确初始化（在 hal_printf_init() 之前）
- 检查编译器是否支持 stdio.h
- 验证 hal_printf.h/c 在项目中

### Q: Printf 输出不显示
**A:**
- 检查串口波特率（默认 115200）
- 验证 USART 发送函数实现正确
- 检查硬件连接和驱动程序

---

## 📚 更多资源

| 文件 | 目的 |
|------|------|
| `PRINTF_README.md` | Printf 库总体介绍 |
| `HAL_PRINTF_GUIDE.md` | 详细的集成指南 (5000+ 字) |
| `PRINTF_QUICK_REFERENCE.md` | 30 秒快速开始卡片 |
| `PRINTF_COMPILER_GUIDE.md` | 编译器特定配置 |
| `hal_printf_integration_template.c` | 可复制的完整模板 |
| `Examples/printf_demo/` | 真实工作示例 |

---

## ✨ 主要特性

- **一键集成** - `hal_printf_init()` 即可启用 printf
- **不负责初始化** - USART 初始化完全由用户控制
- **多编译器支持** - 自动检测 Arm Compiler / GCC / IAR
- **通用 STM32 支持** - F4/H7/L4 系列
- **生产级代码** - 经过测试的生产级实现
- **完整文档** - 从快速开始到深度学习

---

## 📦 License

该 Pack 遵循项目 LICENSE 文件规定的许可证。

---

**生成时间**: 2026-04-11  
**Pack 版本**: 1.1.0  
**下一版本**: 敬请期待
