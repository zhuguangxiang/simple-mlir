
// 引入 MLIR 基础定义
include "mlir/IR/OpBase.td"
include "mlir/IR/AttrTypeBase.td"
include "mlir/Interfaces/SideEffectInterfaces.td"
include "mlir/IR/CommonTypeConstraints.td"  // 包含类型一致性相关的 Traits

// 1. 定义 Dialect
def My_Dialect : Dialect {
  let name = "my";
  let cppNamespace = "::mlir::my";
  let summary = "一个简单的示例方言";
  let useDefaultTypePrinterParser = 1;
}

// 2. 定义自定义类型 (例如一个自定义复数类型)
class My_Type<string name, string typeMnemonic> : TypeDef<My_Dialect, name> {
  let mnemonic = typeMnemonic;
}

def My_CustomType : My_Type<"Custom", "custom"> {
  let mnemonic = "mytype";
  let summary = "自定义数据类型";
  let parameters = (ins "int":$width);
  let assemblyFormat = "`<` $width `>`";
}

// 3. 定义 Op
def My_AddOp : Op<My_Dialect, "add", [Pure
]> {
  let summary = "加法操作";
  let arguments = (ins AnyType:$lhs, AnyType:$rhs);
  let results = (outs AnyType:$result);

  // 声明式打印/解析格式
  let assemblyFormat = "$lhs `:` type($lhs) `,` $rhs `:` type($rhs) attr-dict `->` type($result)";
}

// 生成自定义类型值的操作
def My_ProduceOp : Op<My_Dialect, "produce"> {
  let results = (outs My_CustomType:$res);
  // let assemblyFormat = "attr-dict `:` type($res)";
}

def My_CustomOp : Op<My_Dialect, "print_custom"> {
  // 接受一个自定义类型作为参数
  let arguments = (ins My_CustomType:$input);
  // let assemblyFormat = "$input attr-dict `:` type($input)";
}

// 1. 自定义整数类型
def My_CustomInt : My_Type<"CustomInt", "custom_int"> {
  let summary = "带有自定义属性的整数";
  let parameters = (ins "int":$width);
  let assemblyFormat = "`<` $width `>`";
}

// 2. 自定义对象类型
def My_Object : My_Type<"Object", "object"> {
  let summary = "对象类型";
  let parameters = (ins StringRefParameter<"对象名称">:$name);
  let assemblyFormat = "`<` $name `>`";
}