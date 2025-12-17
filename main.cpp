#include "MyDialect.h"
#include "mlir/Dialect/Arith/IR/Arith.h"
#include "mlir/IR/AsmState.h"
#include "mlir/IR/Builders.h"
#include "mlir/IR/BuiltinOps.h"
#include "mlir/IR/MLIRContext.h"
#include "mlir/IR/Verifier.h"
#include "llvm/Support/raw_ostream.h"
#include <iostream>

int main() {
  mlir::MLIRContext context;
  // 1. 注册并加载需要的方言
  context.getOrLoadDialect<mlir::my::MyDialect>();
  context.loadDialect<mlir::my::MyDialect, mlir::arith::ArithDialect>();

  // 2. 初始化构造器
  mlir::OpBuilder builder(&context);
  mlir::Location loc = builder.getUnknownLoc();

  // 3. 创建最外层的 Module
  auto moduleOp = mlir::ModuleOp::create(loc);
  builder.setInsertionPointToEnd(moduleOp.getBody());

  auto myType = mlir::my::CustomType::get(&context, 64);
  llvm::outs() << "myType: " << myType << "\n";

  // 4. 准备输入数据 (使用标准 i32 类型)
  mlir::Type i32Type = builder.getI32Type();

  // 3. 创建 ProduceOp 来获取一个类型为 !my.custom<64> 的 Value
  // 对应 IR: %0 = my.produce : !my.custom<64>
  auto produceOp = builder.create<mlir::my::ProduceOp>(loc, myType);
  mlir::Value customValue = produceOp.getRes();

  // 4. 【核心回答】使用自定义类型值作为参数创建 CustomOp
  // 对应 IR: my.print_custom %0 : !my.custom<64>
  auto printOp = builder.create<mlir::my::CustomOp>(loc, customValue);

  // 创建两个常量作为加法的输入: %c10 = arith.constant 10 : i32
  auto lhs = builder.create<mlir::arith::ConstantIntOp>(loc, 10, 32);
  auto rhs = builder.create<mlir::arith::ConstantIntOp>(loc, 20, 32);

  // 5. 调用 builder.create 创建你的自定义 Op
  // 语法: builder.create<类名>(位置, 结果类型, 输入1, 输入2)
  auto addOp =
      builder.create<mlir::my::AddOp>(loc,
                                      i32Type, // 结果类型 (result type)
                                      lhs,     // 第一个操作数 (lhs)
                                      rhs      // 第二个操作数 (rhs)
      );

  // 创建 CustomInt: !my.custom_int<64>
  auto myInt = mlir::my::CustomIntType::get(&context, 64);

  // 创建 Object: !my.object<"Buffer">
  auto myObj = mlir::my::ObjectType::get(&context, "Buffer");

  llvm::outs() << "Custom Int: " << myInt << "\n";
  llvm::outs() << "Object Type: " << myObj << "\n";

  // 6. 验证并打印 IR
  if (mlir::failed(mlir::verify(moduleOp))) {
    llvm::errs() << "Module 验证失败\n";
    return 1;
  }

  // 注意：为了演示打印，这里我们通过 emitError 之外的方式展示
  // 在 stand-alone 中通常会打印整个 Module
  std::cout << "--- 生成的 MLIR ---" << std::endl;
  moduleOp.print(llvm::outs());
  std::cout << "\n-----------------" << std::endl;

  return 0;
}