cmake_minimum_required(VERSION 3.13.4)

if(POLICY CMP0068)
  cmake_policy(SET CMP0068 NEW)
  set(CMAKE_BUILD_WITH_INSTALL_NAME_DIR ON)
endif()

if(POLICY CMP0075)
  cmake_policy(SET CMP0075 NEW)
endif()

if(POLICY CMP0077)
  cmake_policy(SET CMP0077 NEW)
endif()

# 强制全局禁用 RTTI
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-rtti -fno-exceptions")

project(MyMLIRProject)

find_package(MLIR REQUIRED CONFIG)
find_package(LLVM REQUIRED CONFIG) # 必须显式找到 LLVM

# 打印路径方便排查（可选）
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")
message(STATUS "Using MLIRConfig.cmake in: ${MLIR_DIR}")

list(APPEND CMAKE_MODULE_PATH "${MLIR_CMAKE_DIR}")
list(APPEND CMAKE_MODULE_PATH "${LLVM_CMAKE_DIR}")

# 核心：必须包含这两个文件
include(TableGen)
include(AddLLVM)
include(AddMLIR)
include(HandleLLVMOptions)

set(MLIR_TABLEGEN_EXE "${LLVM_TOOLS_BINARY_DIR}/mlir-tblgen")
set(LLVM_TABLEGEN_EXE "${LLVM_TOOLS_BINARY_DIR}/llvm-tblgen")

# 之后再进行包含路径设置
include_directories(${LLVM_INCLUDE_DIRS} ${MLIR_INCLUDE_DIRS} ${CMAKE_CURRENT_BINARY_DIR})

link_directories(${LLVM_BUILD_LIBRARY_DIR})
add_definitions(${LLVM_DEFINITIONS})

# 1. 使用 TableGen 生成 C++ 代码
set(LLVM_TARGET_DEFINITIONS MyDialect.td)

# 生成 Dialect 声明
mlir_tablegen(MyDialect.h.inc -gen-dialect-decls)
# 生成 Dialect 定义
mlir_tablegen(MyDialect.cpp.inc -gen-dialect-defs)

# 生成 Type 声明和定义
mlir_tablegen(MyTypes.h.inc -gen-typedef-decls)
mlir_tablegen(MyTypes.cpp.inc -gen-typedef-defs)

# 生成 Op 声明和定义
mlir_tablegen(MyOps.h.inc -gen-op-decls)
mlir_tablegen(MyOps.cpp.inc -gen-op-defs)

add_public_tablegen_target(MyMLIRGen)

# 2. 编译成库
add_library(MyDialectLib STATIC MyDialect.cpp)
target_link_libraries(MyDialectLib PUBLIC MLIRIR
    MLIRSupport
    MLIRSideEffectInterfaces
    )
add_dependencies(MyDialectLib MyMLIRGen)


# get_property(dialect_libs GLOBAL PROPERTY MLIR_DIALECT_LIBS)
# get_property(conversion_libs GLOBAL PROPERTY MLIR_CONVERSION_LIBS)

# # 编译可执行程序
add_executable(my-compiler main.cpp)
# llvm_update_compile_flags(my-compiler)

target_link_libraries(my-compiler PRIVATE
    MyDialectLib
    MLIRIR
    MLIRParser
    MLIRArithDialect
    MLIRSupport
    MLIRSideEffectInterfaces
    LLVMSupport
)

# mlir_check_all_link_libraries(my-compiler)