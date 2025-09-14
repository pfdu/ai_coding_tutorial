#include <gtest/gtest.h>
#include "../include/bitwidth_converter.h"
#include "../include/slice.h"
#include <vector>
#include <cstdint>

class BitwidthConverterTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 测试数据准备
    }
    
    void TearDown() override {
        // 清理工作
    }
    
    // 辅助函数：创建测试slice
    Slice createTestSlice(const std::vector<uint8_t>& data, uint32_t pkt_len, 
                         bool sop = false, bool eop = false) {
        return Slice(static_cast<uint32_t>(data.size()), pkt_len, sop, eop, data);
    }
    
    // 辅助函数：验证slice内容
    void verifySlice(const Slice& slice, const std::vector<uint8_t>& expected_data,
                    uint32_t expected_pkt_len, bool expected_sop, bool expected_eop) {
        EXPECT_EQ(slice.slice_len, expected_data.size());
        EXPECT_EQ(slice.pkt_len, expected_pkt_len);
        EXPECT_EQ(slice.sop, expected_sop);
        EXPECT_EQ(slice.eop, expected_eop);
        EXPECT_EQ(slice.data, expected_data);
    }
};

// 测试1：正常位宽转换 - 数据正好等于目标位宽
TEST_F(BitwidthConverterTest, ExactTargetWidth) {
    std::vector<uint8_t> data = {0x01, 0x02, 0x03, 0x04};
    Slice current = createTestSlice(data, 100, true, false);
    Slice residual; // 空残余
    uint32_t target_width = 4;
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    // 验证输出slice
    verifySlice(result.first, data, 100, true, false);
    // 验证残余为空
    EXPECT_TRUE(result.second.empty());
}

// 测试2：数据小于目标位宽 - 全部作为残余
TEST_F(BitwidthConverterTest, DataSmallerThanTarget) {
    std::vector<uint8_t> data = {0x01, 0x02};
    Slice current = createTestSlice(data, 100, true, false);
    Slice residual;
    uint32_t target_width = 4;
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    // 验证输出slice为空
    EXPECT_TRUE(result.first.empty());
    // 验证残余包含所有数据
    verifySlice(result.second, data, 100, true, false);
}

// 测试3：数据大于目标位宽 - 分割数据
TEST_F(BitwidthConverterTest, DataLargerThanTarget) {
    std::vector<uint8_t> data = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06};
    Slice current = createTestSlice(data, 100, true, false);
    Slice residual;
    uint32_t target_width = 4;
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    // 验证输出slice
    std::vector<uint8_t> expected_output = {0x01, 0x02, 0x03, 0x04};
    verifySlice(result.first, expected_output, 100, true, false);
    
    // 验证残余
    std::vector<uint8_t> expected_residual = {0x05, 0x06};
    verifySlice(result.second, expected_residual, 100, false, false);
}

// 测试4：有残余数据的拼接
TEST_F(BitwidthConverterTest, WithResidualData) {
    std::vector<uint8_t> residual_data = {0x01, 0x02};
    std::vector<uint8_t> current_data = {0x03, 0x04, 0x05};
    
    Slice residual = createTestSlice(residual_data, 100, true, false);
    Slice current = createTestSlice(current_data, 100, false, false);
    uint32_t target_width = 4;
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    // 验证输出slice（前4个字节）
    std::vector<uint8_t> expected_output = {0x01, 0x02, 0x03, 0x04};
    verifySlice(result.first, expected_output, 100, true, false);
    
    // 验证残余（剩余1个字节）
    std::vector<uint8_t> expected_residual = {0x05};
    verifySlice(result.second, expected_residual, 100, false, false);
}

// 测试5：包结束标志处理
TEST_F(BitwidthConverterTest, EndOfPacketHandling) {
    std::vector<uint8_t> data = {0x01, 0x02, 0x03, 0x04};
    Slice current = createTestSlice(data, 100, false, true); // 设置eop
    Slice residual;
    uint32_t target_width = 4;
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    // 验证输出slice保持eop标志
    verifySlice(result.first, data, 100, false, true);
    EXPECT_TRUE(result.second.empty());
}

// 测试6：包结束但数据超过目标位宽
TEST_F(BitwidthConverterTest, EndOfPacketWithExtraData) {
    std::vector<uint8_t> data = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06};
    Slice current = createTestSlice(data, 100, false, true);
    Slice residual;
    uint32_t target_width = 4;
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    // 验证输出slice不是eop（因为还有剩余数据）
    std::vector<uint8_t> expected_output = {0x01, 0x02, 0x03, 0x04};
    verifySlice(result.first, expected_output, 100, false, false);
    
    // 验证残余保持eop标志
    std::vector<uint8_t> expected_residual = {0x05, 0x06};
    verifySlice(result.second, expected_residual, 100, false, true);
}

// 测试7：空输入处理
TEST_F(BitwidthConverterTest, EmptyInputs) {
    Slice current;
    Slice residual;
    uint32_t target_width = 4;
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    // 验证两个输出都为空
    EXPECT_TRUE(result.first.empty());
    EXPECT_TRUE(result.second.empty());
}

// 测试8：只有残余数据
TEST_F(BitwidthConverterTest, OnlyResidualData) {
    std::vector<uint8_t> residual_data = {0x01, 0x02, 0x03, 0x04};
    Slice residual = createTestSlice(residual_data, 100, true, false);
    Slice current; // 空当前数据
    uint32_t target_width = 4;
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    // 验证输出slice
    verifySlice(result.first, residual_data, 100, true, false);
    EXPECT_TRUE(result.second.empty());
}

// 测试9：异常输入 - 目标位宽为0
TEST_F(BitwidthConverterTest, ZeroTargetWidth) {
    std::vector<uint8_t> data = {0x01, 0x02};
    Slice current = createTestSlice(data, 100, false, false);
    Slice residual;
    uint32_t target_width = 0;
    
    EXPECT_THROW(
        BitwidthConverter::convert_bitwidth(current, residual, target_width),
        std::invalid_argument
    );
}

// 测试10：跨包数据处理
TEST_F(BitwidthConverterTest, CrossPacketData) {
    // 第一个包的结尾
    std::vector<uint8_t> residual_data = {0x01, 0x02};
    Slice residual = createTestSlice(residual_data, 100, false, true);
    
    // 第二个包的开始
    std::vector<uint8_t> current_data = {0x03, 0x04, 0x05};
    Slice current = createTestSlice(current_data, 200, true, false);
    
    uint32_t target_width = 4;
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    // 验证输出slice（混合了两个包的数据）
    std::vector<uint8_t> expected_output = {0x01, 0x02, 0x03, 0x04};
    verifySlice(result.first, expected_output, 200, false, false);
    
    // 验证残余
    std::vector<uint8_t> expected_residual = {0x05};
    verifySlice(result.second, expected_residual, 200, false, false);
}

// 测试11：大数据量处理
TEST_F(BitwidthConverterTest, LargeDataProcessing) {
    // 创建大量数据
    std::vector<uint8_t> large_data;
    for (int i = 0; i < 1000; ++i) {
        large_data.push_back(static_cast<uint8_t>(i % 256));
    }
    
    Slice current = createTestSlice(large_data, 1000, true, true);
    Slice residual;
    uint32_t target_width = 64;
    
    auto result = BitwidthConverter::convert_bitwidth(current, residual, target_width);
    
    // 验证输出slice长度
    EXPECT_EQ(result.first.slice_len, target_width);
    EXPECT_EQ(result.first.sop, true);
    EXPECT_EQ(result.first.eop, false);
    
    // 验证残余数据长度
    EXPECT_EQ(result.second.slice_len, 1000 - target_width);
    EXPECT_EQ(result.second.eop, true);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}