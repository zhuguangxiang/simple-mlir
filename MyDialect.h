#ifndef MYDIALECT_H
#define MYDIALECT_H

#include "mlir/IR/Dialect.h"
#include "mlir/IR/OpDefinition.h"
#include "mlir/IR/Types.h"
#include "mlir/Interfaces/SideEffectInterfaces.h"

// 1. 包含由 TableGen 自动生成的 Dialect 声明
// 这会生成 mlir::my::MyDialect 类的定义
#include "MyDialect.h.inc"

// 2. 包含由 TableGen 自动生成的 Type 声明
// 注意：生成的头文件内部通常需要这个宏来导出类
#define GET_TYPEDEF_CLASSES
#include "MyTypes.h.inc"

// 3. 包含由 TableGen 自动生成的 Op 声明
// 注意：生成的头文件内部通常需要这个宏来导出类
#define GET_OP_CLASSES
#include "MyOps.h.inc"

#endif // MYDIALECT_H
