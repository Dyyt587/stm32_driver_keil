# 🔄 自动版本号管理系统

## 📋 功能说明

`clean_pack.py` 脚本现已集成自动版本号管理，无需手动修改版本号！

---

## ✨ 功能特性

### 1️⃣ 自动版本号递增
```
运行脚本时自动检测现有Pack文件的最高版本
自动将版本号加1 (增加patch版本)
示例: 1.1.0 → 1.1.1 → 1.1.2 → ...
```

### 2️⃣ PDSC文件自动更新
```
自动更新PDSC文件中所有版本号
包括：
  ✓ 主<version>标签
  ✓ 所有<release>版本标记
  ✓ 所有组件(component)的Cversion属性
  ✓ 所有示例(example)的version属性
```

### 3️⃣ 日期自动更新
```
自动更新最新版本的发布日期为当前日期
示例: <release version="1.1.2" date="2026-04-11">
```

---

## 🚀 使用方法

### 最简单的方式 - 只需一条命令

```bash
python clean_pack.py
```

**就这样！** 脚本会：
1. ✅ 检测现有Pack版本
2. ✅ 自动计算下一个版本号
3. ✅ 更新PDSC文件所有版本号
4. ✅ 生成新的Pack文件
5. ✅ 显示版本增量信息

### 输出示例

```
📌 Version auto-increment: 1.1.1 → 1.1.2
======================================================================
STM32Community CMSIS-Pack 生成器 (自动版本管理)
======================================================================

Pack Information:
  Vendor:        STM32Community
  Pack Name:     STM32_DRIVE_KEIL
  Version:       1.1.2
  PDSC File:     STM32Community.STM32_DRIVE_KEIL.pdsc
  Output:        cmsis-pack\STM32Community.STM32_DRIVE_KEIL.1.1.2.pack

✓ PDSC file found: STM32Community.STM32_DRIVE_KEIL.pdsc
📝 Updating version in PDSC file to 1.1.2...
✓ PDSC file updated

Creating Pack file...
```

---

## 🔍 版本号递增规则

### 版本格式
```
MAJOR.MINOR.PATCH
例如: 1.1.2
```

### 递增方式
```
最后一位 (PATCH) 自动加1
主版本和次版本保持不变
```

### 示例

| 当前版本 | 运行脚本后 |
|---------|-----------|
| 1.1.0 | → 1.1.1 |
| 1.1.1 | → 1.1.2 |
| 1.1.9 | → 1.1.10 |
| 1.2.5 | → 1.2.6 |

---

## 📂 文件版本同步

运行时自动更新的文件：

### ✅ STM32Community.STM32_DRIVE_KEIL.pdsc
```xml
<package ...>
  <vendor>STM32Community</vendor>
  <name>STM32_DRIVE_KEIL</name>
  <description>STM32 Printf HAL Integration Pack</description>
  <version>1.1.2</version>          <!-- ✓ 自动更新 -->
  ...
  <release version="1.1.2" ...>     <!-- ✓ 自动更新 -->
    <description>Latest Release</description>
  </release>
  ...
  <component Cversion="1.1.2">      <!-- ✓ 自动更新 -->
  ...
  <example version="1.1.2">         <!-- ✓ 自动更新 -->
```

### 📦 生成的Pack文件
```
STM32Community.STM32_DRIVE_KEIL.1.1.2.pack   ← 版本号在文件名中
```

---

## 🎯 版本号场景示例

### 场景1: 首次生成Pack
```
√ 项目中没有任何Pack文件
√ 运行: python clean_pack.py
→ 生成版本: 1.0.0
→ 文件名: STM32Community.STM32_DRIVE_KEIL.1.0.0.pack
```

### 场景2: Bug修复/小改动
```
√ 当前版本: 1.1.0
√ 修复了一个bug
√ 运行: python clean_pack.py
→ 新版本: 1.1.1
→ 文件名: STM32Community.STM32_DRIVE_KEIL.1.1.1.pack
```

### 场景3: 新增功能（使用现有脚本）
```
√ 当前版本: 1.1.2
√ 添加了23个STM32系列支持
√ 运行: python clean_pack.py
→ 新版本: 1.1.3
→ 文件名: STM32Community.STM32_DRIVE_KEIL.1.1.3.pack
```

### 场景4: 多次连续生成
```
第1次: 1.1.0 → 1.1.1
第2次: 1.1.1 → 1.1.2
第3次: 1.1.2 → 1.1.3
第4次: 1.1.3 → 1.1.4
```

---

## 🔧 工作原理

### 版本号检测算法

```python
1. 扫描 cmsis-pack/ 目录
2. 查找所有 *.pack 文件
3. 提取文件名中的版本号
4. 对所有版本进行排序
5. 取最高版本号
6. Patch版本 += 1
7. 返回新版本号
```

### PDSC更新算法

```python
1. 读取PDSC文件内容
2. 查找当前版本号
3. 使用正则表达式替换：
   - version="X.Y.Z" → version="X.Y.(Z+1)"
   - <version>X.Y.Z</version> → <version>X.Y.(Z+1)</version>
4. 更新最新release的日期为当前日期
5. 写回PDSC文件
6. 生成新Pack时包含更新的PDSC
```

---

## ✅ 自动化优势

### 无需手动操作
- ❌ ~~编辑clean_pack.py修改VERSION变量~~
- ❌ ~~手动更新PDSC文件所有版本号~~
- ❌ ~~记住当前版本号是多少~~
- ✅ **只需运行一条命令！**

### 避免版本号冲突
- ✅ 自动检测现有版本
- ✅ 不会生成重复的版本号
- ✅ 版本号严格递增

### 保持一致性
- ✅ 文件名中的版本号
- ✅ PDSC中的主版本号
- ✅ 所有组件版本号
- ✅ 发布日期
都会**自动同步**！

---

## 🐛 故障排除

### 问题1: 版本号没有递增
**症状**: 运行脚本后版本号没有变化
**解决**:
```bash
# 1. 检查cmsis-pack目录中是否有Pack文件
dir cmsis-pack\

# 2. 确保Pack文件名格式正确
# 应该是: STM32Community.STM32_DRIVE_KEIL.X.Y.Z.pack

# 3. 手动检查脚本输出信息
python clean_pack.py
```

### 问题2: PDSC文件未更新
**症状**: PDSC文件版本号未改变
**解决**:
```bash
# 1. 检查PDSC文件权限（是否可写）
# 2. 检查文件是否被其他程序占用
# 3. 查看脚本输出中是否有警告信息
```

### 问题3: Pack文件版本不一致
**症状**: 同时存在多个版本的Pack文件
**症状**: 这是正常的！(用于版本控制)
**说明**: 旧版本保留，新版本生成
```
cmsis-pack/
├── STM32Community.STM32_DRIVE_KEIL.1.1.0.pack  (保留)
├── STM32Community.STM32_DRIVE_KEIL.1.1.1.pack  (保留)
└── STM32Community.STM32_DRIVE_KEIL.1.1.2.pack  (最新) ← 安装这个
```

---

## 📊 版本历史示例

### STM32_DRIVE_KEIL包的版本演进

| 版本 | 日期 | 主要更新 | Pack文件 |
|------|------|---------|---------|
| 1.0.0 | 2025-01-01 | 初始发布 (6个STM32系列) | ✓ |
| 1.1.0 | 2026-04-11 | 扩充到23个系列 | ✓ |
| 1.1.1 | 2026-04-11 | 自动版本号管理 | ✓ |
| 1.1.2 | 2026-04-11 | 配置文件更新 | ✓ (当前) |
| 1.1.3 | (下次运行) | (下次更新) | - |

---

## 🎓 最佳实践

### ✅ 推荐做法

1. **每次修改后立即生成**
   ```bash
   # 修改代码或文档后
   python clean_pack.py
   # 版本号自动递增
   ```

2. **定期检查版本号**
   ```bash
   # 查看现有Pack版本
   dir cmsis-pack\
   ```

3. **保留版本历史**
   ```
   Don't delete old .pack files!
   They're useful for:
   - Version control
   - Rollback if needed
   - Version history tracking
   ```

4. **推送新Pack到仓库**
   ```bash
   git add cmsis-pack/STM32Community.STM32_DRIVE_KEIL.1.1.2.pack
   git commit -m "Release v1.1.2: Auto-version management"
   git push
   ```

### ❌ 避免做法

1. ❌ 不要手动编辑VERSION变量
2. ❌ 不要手动修改PDSC版本号
3. ❌ 不要删除旧的Pack文件
4. ❌ 不要同时运行multiple脚本实例

---

## 📝 脚本工作流程

```
开始
  ↓
检测现有Pack版本
  ↓
计算下一个版本号
  ↓
输出版本增量信息 (📌)
  ↓
更新PDSC文件版本号
  ↓
生成新Pack文件
  ↓
输出成功信息
  ↓
结束
```

---

## 🚀 下一步

1. ✅ **已安装**: 自动版本号管理系统
2. ✅ **已测试**: 版本号递增功能 (1.1.0 → 1.1.1 → 1.1.2)
3. ✅ **已验证**: PDSC文件自动更新
4. **下次**: 每次运行脚本时版本号自动+1

---

## 📞 快速参考

| 任务 | 命令 | 结果 |
|------|------|------|
| 生成Pack (版本号自动加1) | `python clean_pack.py` | 新Pack文件 + 版本号递增 |
| 查看现有版本 | `dir cmsis-pack\` | 列出所有Pack文件 |
| 查看脚本代码 | `cat clean_pack.py` | 查看实现细节 |

---

**状态**: ✓ 已启用自动版本号管理  
**测试**: ✓ 已验证 (1.1.0 → 1.1.1 → 1.1.2)  
**可靠性**: ✓ 生产级别

