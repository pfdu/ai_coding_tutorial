#include "../include/bitwidth_converter.h"
#include "../include/slice.h"
#include <algorithm>
#include <stdexcept>
#include <vector>
#include <cstdint>

std::pair<Slice, Slice> BitwidthConverter::convert_bitwidth(
    const Slice& current, 
    const Slice& residual, 
    uint32_t target_width) {
    
    // 输入验证
    if (target_width == 0) {
        throw std::invalid_argument("Target width cannot be zero");
    }
    
    // 如果当前slice和残余都为空，返回空结果
    if (current.empty() && residual.empty()) {
        return std::make_pair(Slice(), Slice());
    }
    
    // 合并残余数据和当前数据
    std::vector<uint8_t> merged_data = merge_data(residual, current);
    
    // 如果合并后的数据不足目标位宽，全部作为残余返回
    if (merged_data.size() < target_width) {
        Slice new_residual;
        new_residual.slice_len = static_cast<uint32_t>(merged_data.size());
        new_residual.pkt_len = current.empty() ? residual.pkt_len : current.pkt_len;
        new_residual.sop = residual.empty() ? current.sop : residual.sop;
        new_residual.eop = current.eop;  // 保持当前的eop状态
        new_residual.data = merged_data;
        
        return std::make_pair(Slice(), new_residual);
    }
    
    // 计算输出slice的属性
    uint32_t output_pkt_len = current.empty() ? residual.pkt_len : current.pkt_len;
    bool output_sop = residual.empty() ? current.sop : residual.sop;
    
    // 检查是否为包结束
    bool output_eop = false;
    size_t output_length = target_width;
    
    // 如果当前是包结束，且合并数据长度正好等于目标位宽，则输出也是包结束
    if (current.eop && merged_data.size() == target_width) {
        output_eop = true;
    }
    // 如果当前是包结束，但数据超过目标位宽，则输出不是包结束
    else if (current.eop && merged_data.size() > target_width) {
        output_eop = false;
    }
    
    // 创建输出slice
    Slice output_slice = create_slice(
        merged_data, 
        0, 
        output_length, 
        output_pkt_len, 
        output_sop, 
        output_eop
    );
    
    // 创建新的残余slice
    Slice new_residual;
    if (merged_data.size() > target_width) {
        size_t remaining_length = merged_data.size() - target_width;
        new_residual = create_slice(
            merged_data,
            target_width,
            remaining_length,
            output_pkt_len,
            false,  // 残余数据不是包起始
            current.eop  // 保持原始的eop状态
        );
    }
    
    return std::make_pair(output_slice, new_residual);
}

std::vector<uint8_t> BitwidthConverter::merge_data(
    const Slice& first, 
    const Slice& second) {
    
    std::vector<uint8_t> result;
    
    // 添加第一个slice的数据
    if (!first.empty()) {
        result.insert(result.end(), first.data.begin(), first.data.end());
    }
    
    // 添加第二个slice的数据
    if (!second.empty()) {
        result.insert(result.end(), second.data.begin(), second.data.end());
    }
    
    return result;
}

Slice BitwidthConverter::create_slice(
    const std::vector<uint8_t>& data,
    size_t start_pos,
    size_t length,
    uint32_t pkt_len,
    bool is_sop,
    bool is_eop) {
    
    if (start_pos + length > data.size()) {
        throw std::out_of_range("Invalid slice range");
    }
    
    Slice slice;
    slice.slice_len = static_cast<uint32_t>(length);
    slice.pkt_len = pkt_len;
    slice.sop = is_sop;
    slice.eop = is_eop;
    
    // 复制指定范围的数据
    slice.data.assign(
        data.begin() + start_pos, 
        data.begin() + start_pos + length
    );
    
    return slice;
}