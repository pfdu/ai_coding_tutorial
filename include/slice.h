#ifndef SLICE_H
#define SLICE_H

#include <vector>
#include <cstdint>
#include <memory>

/**
 * @brief 网络芯片仿真中的数据切片结构
 * 
 * 用于表示网络数据包的一个片段，包含长度信息、包边界标志和实际数据
 */
struct Slice {
    uint32_t slice_len;  ///< 当前slice的长度（字节数）
    uint32_t pkt_len;    ///< 整个数据包的总长度（字节数）
    bool sop;            ///< Start of Packet - 包起始标志
    bool eop;            ///< End of Packet - 包结束标志
    std::vector<uint8_t> data;  ///< 实际的数据内容
    
    /**
     * @brief 默认构造函数
     */
    Slice() : slice_len(0), pkt_len(0), sop(false), eop(false) {}
    
    /**
     * @brief 带参数的构造函数
     * @param len 切片长度
     * @param total_len 包总长度
     * @param start_of_pkt 是否为包起始
     * @param end_of_pkt 是否为包结束
     * @param slice_data 数据内容
     */
    Slice(uint32_t len, uint32_t total_len, bool start_of_pkt, bool end_of_pkt, 
          const std::vector<uint8_t>& slice_data)
        : slice_len(len), pkt_len(total_len), sop(start_of_pkt), eop(end_of_pkt), data(slice_data) {}
    
    /**
     * @brief 检查slice是否为空
     * @return true if empty, false otherwise
     */
    bool empty() const {
        return slice_len == 0 || data.empty();
    }
    
    /**
     * @brief 获取实际数据大小
     * @return 数据字节数
     */
    size_t size() const {
        return data.size();
    }
    
    /**
     * @brief 清空slice
     */
    void clear() {
        slice_len = 0;
        pkt_len = 0;
        sop = false;
        eop = false;
        data.clear();
    }
};

#endif // SLICE_H