#include "../include/slice.h"
#include "../include/bitwidth_converter.h"
#include <iostream>
#include <vector>
#include <iomanip>
#include <cstdint>
#include <string>

/**
 * @brief 打印slice信息的辅助函数
 */
void printSlice(const Slice& slice, const std::string& name) {
    std::cout << name << ":\n";
    std::cout << "  slice_len: " << slice.slice_len << "\n";
    std::cout << "  pkt_len: " << slice.pkt_len << "\n";
    std::cout << "  sop: " << (slice.sop ? "true" : "false") << "\n";
    std::cout << "  eop: " << (slice.eop ? "true" : "false") << "\n";
    std::cout << "  data: ";
    for (size_t i = 0; i < slice.data.size(); ++i) {
        std::cout << "0x" << std::hex << std::setw(2) << std::setfill('0') 
                  << static_cast<int>(slice.data[i]);
        if (i < slice.data.size() - 1) std::cout << " ";
    }
    std::cout << std::dec << "\n\n";
}

/**
 * @brief 演示基本位宽转换功能
 */
void demonstrateBasicConversion() {
    std::cout << "=== 演示1: 基本位宽转换 ===\n";
    
    // 创建测试数据：6字节数据，目标位宽4字节
    std::vector<uint8_t> data = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06};
    Slice current(6, 100, true, false, data);
    Slice residual; // 空残余
    uint32_t target_width = 4;
    
    std::cout << "输入参数：\n";
    printSlice(current, "current");
    printSlice(residual, "residual");
    std::cout << "target_width: " << target_width << "\n\n";
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    std::cout << "转换结果：\n";
    printSlice(result.first, "output_slice");
    printSlice(result.second, "new_residual");
    
    std::cout << "说明：输入6字节数据，按4字节位宽转换，输出4字节slice，剩余2字节\n\n";
}

/**
 * @brief 演示残余数据拼接
 */
void demonstrateResidualMerging() {
    std::cout << "=== 演示2: 残余数据拼接 ===\n";
    
    // 上次剩余2字节
    std::vector<uint8_t> residual_data = {0xAA, 0xBB};
    Slice residual(2, 100, true, false, residual_data);
    
    // 当前输入3字节
    std::vector<uint8_t> current_data = {0xCC, 0xDD, 0xEE};
    Slice current(3, 100, false, false, current_data);
    
    uint32_t target_width = 4;
    
    std::cout << "输入参数：\n";
    printSlice(current, "current");
    printSlice(residual, "residual");
    std::cout << "target_width: " << target_width << "\n\n";
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    std::cout << "转换结果：\n";
    printSlice(result.first, "output_slice");
    printSlice(result.second, "new_residual");
    
    std::cout << "说明：残余2字节 + 当前3字节 = 5字节，输出4字节slice，剩余1字节\n\n";
}

/**
 * @brief 演示包边界处理
 */
void demonstratePacketBoundary() {
    std::cout << "=== 演示3: 包边界处理 ===\n";
    
    // 包结束的数据，正好等于目标位宽
    std::vector<uint8_t> data = {0x11, 0x22, 0x33, 0x44};
    Slice current(4, 100, false, true, data); // 设置eop=true
    Slice residual;
    uint32_t target_width = 4;
    
    std::cout << "输入参数：\n";
    printSlice(current, "current");
    printSlice(residual, "residual");
    std::cout << "target_width: " << target_width << "\n\n";
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    std::cout << "转换结果：\n";
    printSlice(result.first, "output_slice");
    printSlice(result.second, "new_residual");
    
    std::cout << "说明：包结束数据正好等于目标位宽，输出slice保持eop标志\n\n";
}

/**
 * @brief 演示数据不足目标位宽的情况
 */
void demonstrateInsufficientData() {
    std::cout << "=== 演示4: 数据不足目标位宽 ===\n";
    
    // 只有2字节数据，目标位宽4字节
    std::vector<uint8_t> data = {0xFF, 0xEE};
    Slice current(2, 50, true, false, data);
    Slice residual;
    uint32_t target_width = 4;
    
    std::cout << "输入参数：\n";
    printSlice(current, "current");
    printSlice(residual, "residual");
    std::cout << "target_width: " << target_width << "\n\n";
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    std::cout << "转换结果：\n";
    printSlice(result.first, "output_slice");
    printSlice(result.second, "new_residual");
    
    std::cout << "说明：数据不足目标位宽，全部作为残余数据保存\n\n";
}

/**
 * @brief 演示连续处理多个slice
 */
void demonstrateContinuousProcessing() {
    std::cout << "=== 演示5: 连续处理多个slice ===\n";
    
    Slice residual; // 初始无残余
    uint32_t target_width = 4;
    
    // 模拟连续处理3个slice
    std::vector<std::vector<uint8_t>> input_data = {
        {0x01, 0x02, 0x03},      // 第1个slice: 3字节
        {0x04, 0x05, 0x06, 0x07}, // 第2个slice: 4字节  
        {0x08, 0x09}             // 第3个slice: 2字节
    };
    
    for (size_t i = 0; i < input_data.size(); ++i) {
        std::cout << "处理第" << (i+1) << "个slice:\n";
        
        Slice current(static_cast<uint32_t>(input_data[i].size()), 100, 
                     i == 0, i == input_data.size()-1, input_data[i]);
        
        std::cout << "输入：\n";
        printSlice(current, "current");
        printSlice(residual, "residual");
        
        auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
        
        std::cout << "输出：\n";
        if (!result.first.empty()) {
            printSlice(result.first, "output_slice");
        } else {
            std::cout << "output_slice: 空\n\n";
        }
        
        // 更新残余数据用于下次处理
        residual = result.second;
        printSlice(residual, "updated_residual");
        
        std::cout << "---\n";
    }
    
    std::cout << "说明：连续处理展示了残余数据在多次转换中的累积和使用\n\n";
}

int main() {
    std::cout << "网络芯片仿真 - 位宽转换功能演示\n";
    std::cout << "=====================================\n\n";
    
    try {
        demonstrateBasicConversion();
        demonstrateResidualMerging();
        demonstratePacketBoundary();
        demonstrateInsufficientData();
        demonstrateContinuousProcessing();
        
        std::cout << "演示完成！\n";
        std::cout << "\n提示：可以通过修改target_width参数体验不同的位宽转换效果\n";
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}