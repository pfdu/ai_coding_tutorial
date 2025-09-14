#!/bin/bash

# AI辅助编程教程 - 自动构建脚本
# 用于快速编译和测试项目

set -e  # 遇到错误时退出

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# 打印带颜色的消息
print_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# 检查依赖
check_dependencies() {
    print_info "检查构建依赖..."
    
    # 检查CMake
    if ! command -v cmake &> /dev/null; then
        print_error "CMake未安装，请先安装CMake 3.14+"
        exit 1
    fi
    
    # 检查编译器
    if ! command -v g++ &> /dev/null && ! command -v clang++ &> /dev/null; then
        print_error "未找到C++编译器，请安装GCC或Clang"
        exit 1
    fi
    
    print_success "依赖检查通过"
}

# 清理构建目录
clean_build() {
    print_info "清理构建目录..."
    if [ -d "build" ]; then
        rm -rf build
        print_success "构建目录已清理"
    fi
}

# 创建构建目录
create_build_dir() {
    print_info "创建构建目录..."
    mkdir -p build
    cd build
}

# 配置项目
configure_project() {
    print_info "配置项目..."
    cmake .. -DCMAKE_BUILD_TYPE=Release
    if [ $? -eq 0 ]; then
        print_success "项目配置完成"
    else
        print_error "项目配置失败"
        exit 1
    fi
}

# 编译项目
build_project() {
    print_info "编译项目..."
    make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
    if [ $? -eq 0 ]; then
        print_success "项目编译完成"
    else
        print_error "项目编译失败"
        exit 1
    fi
}

# 运行测试
run_tests() {
    print_info "运行单元测试..."
    if [ -f "test_bitwidth_converter" ]; then
        ./test_bitwidth_converter
        if [ $? -eq 0 ]; then
            print_success "所有测试通过"
        else
            print_error "测试失败"
            exit 1
        fi
    else
        print_warning "测试可执行文件不存在，跳过测试"
    fi
}

# 运行演示
run_demo() {
    print_info "运行功能演示..."
    if [ -f "demo" ]; then
        echo
        print_info "=== 功能演示开始 ==="
        ./demo
        print_info "=== 功能演示结束 ==="
        echo
    else
        print_warning "演示可执行文件不存在，跳过演示"
    fi
}

# 显示帮助信息
show_help() {
    echo "AI辅助编程教程 - 构建脚本"
    echo
    echo "用法: $0 [选项]"
    echo
    echo "选项:"
    echo "  -h, --help     显示此帮助信息"
    echo "  -c, --clean    清理构建目录"
    echo "  -t, --test     只运行测试（需要先构建）"
    echo "  -d, --demo     只运行演示（需要先构建）"
    echo "  --no-test      构建但不运行测试"
    echo "  --no-demo      构建但不运行演示"
    echo
    echo "示例:"
    echo "  $0              # 完整构建、测试和演示"
    echo "  $0 --clean     # 清理构建目录"
    echo "  $0 --no-demo   # 构建和测试，但不运行演示"
}

# 主函数
main() {
    local clean_only=false
    local test_only=false
    local demo_only=false
    local run_tests_flag=true
    local run_demo_flag=true
    
    # 解析命令行参数
    while [[ $# -gt 0 ]]; do
        case $1 in
            -h|--help)
                show_help
                exit 0
                ;;
            -c|--clean)
                clean_only=true
                shift
                ;;
            -t|--test)
                test_only=true
                shift
                ;;
            -d|--demo)
                demo_only=true
                shift
                ;;
            --no-test)
                run_tests_flag=false
                shift
                ;;
            --no-demo)
                run_demo_flag=false
                shift
                ;;
            *)
                print_error "未知选项: $1"
                show_help
                exit 1
                ;;
        esac
    done
    
    # 显示项目信息
    echo
    print_info "AI辅助编程教程 - 网络芯片仿真位宽转换"
    print_info "======================================"
    echo
    
    # 执行相应操作
    if [ "$clean_only" = true ]; then
        clean_build
        print_success "清理完成"
        return 0
    fi
    
    if [ "$test_only" = true ]; then
        if [ -d "build" ] && [ -f "build/test_bitwidth_converter" ]; then
            cd build
            run_tests
        else
            print_error "请先构建项目"
            exit 1
        fi
        return 0
    fi
    
    if [ "$demo_only" = true ]; then
        if [ -d "build" ] && [ -f "build/demo" ]; then
            cd build
            run_demo
        else
            print_error "请先构建项目"
            exit 1
        fi
        return 0
    fi
    
    # 完整构建流程
    check_dependencies
    clean_build
    create_build_dir
    configure_project
    build_project
    
    if [ "$run_tests_flag" = true ]; then
        run_tests
    fi
    
    if [ "$run_demo_flag" = true ]; then
        run_demo
    fi
    
    echo
    print_success "构建完成！"
    print_info "可执行文件位置:"
    print_info "  - 测试程序: build/test_bitwidth_converter"
    print_info "  - 演示程序: build/demo"
    echo
}

# 执行主函数
main "$@"