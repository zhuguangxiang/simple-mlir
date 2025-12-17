
#include "MyDialect.h"
#include "mlir/IR/Builders.h"
#include "mlir/IR/DialectImplementation.h"
#include "llvm/ADT/TypeSwitch.h"

#define GET_TYPEDEF_CLASSES
#include "MyTypes.cpp.inc"

// 包含生成的声明和定义
#include "MyDialect.cpp.inc"

#define GET_OP_CLASSES
#include "MyOps.cpp.inc"

void mlir::my::MyDialect::initialize() {
  addTypes<
#define GET_TYPEDEF_LIST
#include "MyTypes.cpp.inc"
      >();

  // 注册 Ops 和 Types
  addOperations<
#define GET_OP_LIST
#include "MyOps.cpp.inc"
      >();
}