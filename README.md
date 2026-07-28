# DhrystoneMillionAndroid_DMIPS / Dhrystone 百万 DMIPS 安卓测试

[English](#english) | [中文](#chinese)

---

## English

A native Android DMIPS benchmark app using the **Dhrystone 2.1** algorithm to measure CPU integer performance on ARM chips. Supports **ARMv7 (32-bit)** and **ARMv8 (64-bit)**, **Android 8.0+**, with per-core binding and multi-core total DMIPS calculation.

### Features

- **Dhrystone 2.1 Standard C Implementation** — Industry-standard integer benchmark (VAX 11/780 reference = 1757 Dhrystones/sec = 1 DMIPS)
- **Per-Core Affinity Testing** — Pins benchmark thread to each CPU core via `sched_setaffinity`, tests cores sequentially
- **Warmup + Measurement** — 3 internal rounds per test (round 1 discarded, rounds 2-3 averaged)
- **Total DMIPS** — Sum of all individual core averages
- **NEON Optimization** — armeabi-v7a compiled with `-mfpu=neon`; arm64-v8a with `-ftree-vectorize`
- **-O1 Optimization** — Balanced compiler optimization level for accurate benchmark results
- **Minimal Dependencies** — Pure C native code, AndroidX AppCompat only

### DMIPS Calculation

```
DMIPS = Dhrystones_per_Second / 1757.0

where:
  Dhrystones_per_Second = iterations / elapsed_seconds
  1757 = VAX 11/780 reference (1 DMIPS)
```

### Build

**Prerequisites:** Android SDK 34+, NDK 26.1+, CMake 3.22.1+, Gradle 8.4+, Java 17+

```bash
echo "sdk.dir=$ANDROID_HOME" > local.properties
./gradlew assembleDebug
# APK: app/build/outputs/apk/debug/app-debug.apk
```

### Compiler Flags

**Gradle (`app/build.gradle`):** `cFlags "-O1"`

**CMake (`app/src/main/cpp/CMakeLists.txt`):**

| ABI | Flags |
|-----|-------|
| `armeabi-v7a` | `-mfpu=neon -mfloat-abi=softfp -ftree-vectorize` |
| `arm64-v8a` | `-ftree-vectorize` |

> **Why `-O1`?** Higher optimization levels (`-O2`, `-O3`) trigger aggressive dead-code elimination in Clang/LLVM, optimizing away the benchmark loop. `-O1` provides optimization while preserving benchmark fidelity.

### Usage

1. Install APK, launch app
2. Tap **"Run Benchmark"** or **"Total"**
3. Wait for per-core results and total DMIPS

### Expected Results

| Chip | Per-Core DMIPS |
|------|---------------|
| Cortex-A55 | 1,000 – 1,500 |
| Cortex-A76/A78 | 4,000 – 6,000 |
| Cortex-X1/X2 | 6,000 – 8,000 |

### Requirements

- Min SDK: Android 8.0 (API 26)
- ABI: arm64-v8a, armeabi-v7a
- Permissions: None

### License

MIT — see [LICENSE](LICENSE)

---

## 中文

基于 **Dhrystone 2.1** 算法的原生 Android DMIPS 性能测试应用。支持 **ARMv7 (32-bit)** 和 **ARMv8 (64-bit)**，最低兼容 **Android 8.0**，支持逐核绑核测试和多核总 DMIPS 计算。

### 功能特性

- **Dhrystone 2.1 标准 C 实现** — 业界标准整数性能基准（VAX 11/780 基准 = 1757 Dhrystones/秒 = 1 DMIPS）
- **逐核绑核测试** — 通过 `sched_setaffinity` 将测试线程绑定到每个 CPU 核心，顺序测试
- **预热 + 测量** — 每次测试内部执行 3 轮（第 1 轮丢弃作预热，第 2-3 轮取平均值）
- **总 DMIPS** — 所有核心平均值之和
- **NEON 优化** — armeabi-v7a 使用 `-mfpu=neon` 编译；arm64-v8a 使用 `-ftree-vectorize`
- **-O1 编译优化** — 平衡的优化级别，确保基准测试结果准确
- **极简依赖** — 纯 C 原生代码，仅依赖 AndroidX AppCompat

### DMIPS 计算公式

```
DMIPS = 每秒Dhrystone迭代数 / 1757.0

其中：
  每秒Dhrystone迭代数 = 迭代次数 / 耗时秒数
  1757 = VAX 11/780 参考值（1 DMIPS）
```

### 编译

**环境要求：** Android SDK 34+, NDK 26.1+, CMake 3.22.1+, Gradle 8.4+, Java 17+

```bash
echo "sdk.dir=$ANDROID_HOME" > local.properties
./gradlew assembleDebug
# APK 输出: app/build/outputs/apk/debug/app-debug.apk
```

### 编译参数

**Gradle (`app/build.gradle`):** `cFlags "-O1"`

**CMake (`app/src/main/cpp/CMakeLists.txt`):**

| ABI | 编译标志 |
|-----|---------|
| `armeabi-v7a` | `-mfpu=neon -mfloat-abi=softfp -ftree-vectorize` |
| `arm64-v8a` | `-ftree-vectorize` |

> **为什么是 `-O1`？** 更高的优化级别（`-O2`、`-O3`）会触发 Clang/LLVM 激进的死代码消除，可能将整个基准测试循环优化掉。`-O1` 在保证优化效果的同时保留基准测试的准确性。

### 使用方法

1. 安装 APK 并启动应用
2. 点击 **"Run Benchmark"** 或 **"Total"** 按钮
3. 等待逐核结果显示和总 DMIPS 计算

### 参考数据

| 芯片 | 单核 DMIPS |
|------|-----------|
| Cortex-A55 | 1,000 – 1,500 |
| Cortex-A76/A78 | 4,000 – 6,000 |
| Cortex-X1/X2 | 6,000 – 8,000 |

### 系统要求

- 最低 SDK: Android 8.0 (API 26)
- 架构: arm64-v8a, armeabi-v7a
- 权限: 无

### 开源协议

MIT — 详见 [LICENSE](LICENSE)
