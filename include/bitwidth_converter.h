#ifndef BITWIDTH_CONVERTER_H
#define BITWIDTH_CONVERTER_H

#include "slice.h"
#include <utility>
#include <cstdint>

/**
 * @brief 网络芯片仿真位宽转换器
 * 
 * 提供数据位宽转换功能，支持将输入的数据切片按照目标位宽进行重新组织
 */
class BitwidthConverter {
public:
    /**
     * @brief 位宽转换函数
     * 
     * 将输入的slice和残余数据按照目标位宽进行转换，返回新的slice和剩余数据
     * 
     * @param current 当前输入的slice
     * @param residual 上次处理剩余的slice数据
     * @param target_width 目标位宽（字节数）
     * @return std::pair<Slice, Slice> 第一个为转换后的slice，第二个为剩余数据
     * 
     * @note 处理逻辑：
     * 1. 将residual和current的数据进行拼接
     * 2. 如果拼接后的数据长度 >= target_width，则生成新的slice
     * 3. 剩余不足target_width的数据作为residual返回
     * 4. 正确维护sop/eop标志
     */
    static std::pair<Slice, Slice> convert_bitwidth(
        const Slice& current, 
        const Slice& residual, 
        uint32_t target_width
    );
    
private:
    /**
     * @brief 合并两个slice的数据
     * @param first 第一个slice
     * @param second 第二个slice
     * @return 合并后的数据向量
     */
    static std::vector<uint8_t> merge_data(
        const Slice& first, 
        const Slice& second
    );
    
    /**
     * @brief 创建输出slice
     * @param data 数据内容
     * @param start_pos 起始位置
     * @param length 长度
     * @param pkt_len 包总长度
     * @param is_sop 是否为包起始
     * @param is_eop 是否为包结束
     * @return 创建的slice
     */
    static Slice create_slice(
        const std::vector<uint8_t>& data,
        size_t start_pos,
        size_t length,
        uint32_t pkt_len,
        bool is_sop,
        bool is_eop
    );
};

#endif // BITWIDTH_CONVERTER_H