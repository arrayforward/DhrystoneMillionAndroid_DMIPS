# Design Documentation / 设计文档

[English](#english-design) | [中文](#chinese-design)

---

## English Design

### Architecture

```
┌─────────────────────────────────────────────┐
│              Android App (Java)              │
│  MainActivity ─── DhrystoneJNI (JNI)        │
└──────────────────┬──────────────────────────┘
                   │ JNI
┌──────────────────┴──────────────────────────┐
│               Native C Layer                 │
│  dhry_jni.c  — Thread + core affinity       │
│  dhry_1.c    — Dhrystone 2.1 + measurement  │
│  dhry.h      — Type definitions & globals   │
└─────────────────────────────────────────────┘
```

### Measurement Method

Each `dhrystone_measure_dmips()` call runs **3 timed rounds**:

| Round | Purpose | Used? |
|-------|---------|-------|
| 1 | Warmup (cache, CPU freq ramp-up) | Discarded |
| 2 | Measurement | Averaged |
| 3 | Measurement | Averaged |

**Result = (Round_2 + Round_3) / 2**

Timing uses `clock_gettime(CLOCK_MONOTONIC)` at microsecond precision.

### DMIPS Formula

```
DMIPS = (iterations / seconds) / 1757.0
```

1757 = Dhrystones/second on VAX 11/780 (1 DMIPS reference).

### Per-Core Testing

```
for each core (Java loop):
    runDhrystoneOnCore(core_id, duration)
      → pthread_create → sched_setaffinity(core_id) → run → join
    result recorded
```

Java runs 2 calls per core, keeps the last (already warmed) result.

### Compiler Flags Design

```groovy
// app/build.gradle
cFlags "-O1"
```

```cmake
# CMakeLists.txt
arm64-v8a:  -ftree-vectorize
armeabi-v7a: -mfpu=neon -mfloat-abi=softfp -ftree-vectorize
```

**-O1 Rationale:** Higher levels (O2/O3) cause Clang DCE to eliminate the benchmark. O1 provides optimization without breaking correctness.

---

## Chinese Design

### 架构设计

```
┌─────────────────────────────────────────────┐
│              Android App (Java)              │
│  MainActivity ─── DhrystoneJNI (JNI)        │
└──────────────────┬──────────────────────────┘
                   │ JNI
┌──────────────────┴──────────────────────────┐
│               Native C Layer                 │
│  dhry_jni.c  — 线程创建 + 核心绑定           │
│  dhry_1.c    — Dhrystone 2.1 + 测量引擎     │
│  dhry.h      — 类型定义 + 全局变量           │
└─────────────────────────────────────────────┘
```

### 测量方法

每次 `dhrystone_measure_dmips()` 调用会执行 **3 轮计时测试**：

| 轮次 | 用途 | 是否采用 |
|------|------|---------|
| 第1轮 | 预热（缓存、CPU频率提升） | 丢弃 |
| 第2轮 | 正式测量 | 取平均值 |
| 第3轮 | 正式测量 | 取平均值 |

**结果 = (第2轮 + 第3轮) / 2**

计时使用 `clock_gettime(CLOCK_MONOTONIC)`，微秒级精度。

### DMIPS 公式

```
DMIPS = (迭代次数 / 耗时秒数) / 1757.0
```

1757 = VAX 11/780 每秒 Dhrystones 数（1 DMIPS 基准）。

### 逐核测试流程

```
遍历每个核心（Java 循环）:
    runDhrystoneOnCore(core_id, duration)
      → pthread_create → sched_setaffinity(core_id) → 运行 → join
    记录结果
```

Java 层每核调用 2 次，取最后 1 次（已充分预热）的结果。

### 编译参数设计

```groovy
// app/build.gradle
cFlags "-O1"
```

```cmake
# CMakeLists.txt
arm64-v8a:  -ftree-vectorize
armeabi-v7a: -mfpu=neon -mfloat-abi=softfp -ftree-vectorize
```

**-O1 的原因：** 更高的优化级别（O2/O3）会导致 Clang 的死代码消除将基准测试循环优化掉。O1 在提供优化的同时保持基准测试的正确性。

### 核心实现细节

**Dhrystone 2.1 标准主循环**（每次迭代执行）：

```
Proc_5 → Proc_4 → [局部变量初始化] → Proc_8 → Proc_1
→ [for循环: Func_1/Proc_6] → [算术运算] → Proc_2
```

包含的操作类型：
- 整数算术（加、减、乘、除）
- 数组索引与赋值
- 结构体操作与拷贝
- 字符串操作（strcpy、strcmp）
- 指针解引用
- 条件分支（if/else、while）
- 函数调用与参数传递

## Project Structure / 项目结构

```
dmips/
├── app/
│   ├── build.gradle              # Gradle + NDK + cFlags配置
│   └── src/main/
│       ├── AndroidManifest.xml
│       ├── cpp/
│       │   ├── CMakeLists.txt    # CMake + NEON编译参数
│       │   ├── dhry.h            # 类型定义
│       │   ├── dhry_1.c          # Dhrystone 2.1实现
│       │   └── dhry_jni.c        # JNI桥接
│       ├── java/com/example/dmips/
│       │   ├── DhrystoneJNI.java # JNI声明
│       │   └── MainActivity.java # 主界面
│       └── res/                  # 资源文件
├── build.gradle                   # 根Gradle
├── settings.gradle
├── gradle.properties
├── docs/
│   └── DESIGN.md                  # 本文档
├── README.md
└── LICENSE
```
