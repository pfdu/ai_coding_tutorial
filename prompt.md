# 网络芯片仿真位宽转换功能开发任务

## 项目背景
作为网络芯片仿真开发人员，需要开发一个数据位宽转换功能，用于处理不同位宽的网络数据包slice。

## 功能需求

### 1. Slice数据结构定义
创建一个Slice结构体，包含以下字段：
- `slice_len`: 当前slice的有效数据长度（字节）
- `pkt_len`: 整个数据包的长度（字节）
- `sop`: 包开始标志（Start of Packet）
- `eop`: 包结束标志（End of Packet）
- `data`: 数据内容（std::vector<uint8_t>）

### 2. 位宽转换器实现
创建BitwidthConverter类，实现以下功能：
- 静态方法`convert_bitwidth(current_slice, residual_slice, target_width)`
- 将输入的slice数据转换为指定目标位宽
- 处理残余数据的拼接和分割
- 正确处理包边界（sop/eop标志）
- 返回转换后的slice和新的残余数据

### 3. 核心算法逻辑
- 合并当前slice和残余数据
- 根据目标位宽分割数据
- 保持包边界标志的正确性
- 处理数据不足和数据超量的情况

## 开发要求

### 项目结构
```
ai_coding_tutorial/
├── include/
│   ├── slice.h
│   └── bitwidth_converter.h
├── src/
│   └── bitwidth_converter.cpp
├── tests/
│   └── test_bitwidth_converter.cpp
├── examples/
│   └── demo.cpp
├── CMakeLists.txt
├── build.sh
└── README.md
```

### 代码实现要求
1. **头文件设计**：
   - slice.h: 定义Slice结构体，包含构造函数、empty()、size()、clear()方法
   - bitwidth_converter.h: 定义BitwidthConverter类和静态方法

2. **实现文件**：
   - bitwidth_converter.cpp: 实现完整的位宽转换逻辑
   - 包含merge_data和create_slice私有辅助方法

3. **测试用例**（使用gtest框架）：
   - 正常位宽转换测试
   - 目标位宽与输入完全匹配测试
   - 残余数据拼接测试
   - 包边界处理测试
   - 空输入处理测试
   - 数据不足处理测试
   - 数据超量处理测试
   - 跨包数据处理测试
   - 异常参数处理测试
   - 大数据量处理测试
   - 连续处理流程测试

4. **演示程序**：
   - 创建5个典型场景的演示
   - 包含详细的输出信息和说明

5. **构建配置**：
   - CMakeLists.txt支持C++17标准
   - 集成Google Test框架
   - 创建库文件和可执行文件
   - 支持测试和演示程序

6. **自动化脚本**：
   - build.sh脚本实现一键编译、测试和演示
   - 包含依赖检查和错误处理

## 技术规范
- 使用C++17标准
- 遵循Google C++编程规范
- 所有方法都要有适当的错误处理
- 代码要有清晰的注释
- 测试覆盖率要达到90%以上

## 交付要求
请按照以上需求，一次性生成完整的项目代码，包括：
1. 所有头文件和源文件
2. 完整的测试套件
3. 演示程序
4. 构建配置文件
5. 自动化构建脚本
6. 项目文档

生成后请编译运行，确保所有测试通过，并展示演示程序的执行结果。