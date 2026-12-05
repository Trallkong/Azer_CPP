// 只给 clangd 用的补丁头，通过 .clangd 的 CompileFlags.Add 强制 -include 进每个 TU。
// 不影响真正的 GCC 构建（CMake 不知道这个文件存在）。
//
// 撤销 CLion 从 GCC 工具链带进来的 bf16 预定义宏：
// libstdc++ 16 的 <format> 用 __BFLT16_DIG__ 声明 _M_bf16，
// 却用 __STDCPP_BFLOAT16_T__ 去使用它 -> "no member named '_M_bf16'"。
#ifdef __STDCPP_BFLOAT16_T__
#undef __STDCPP_BFLOAT16_T__
#endif
#ifdef __BFLT16_DIG__
#undef __BFLT16_DIG__
#endif
#ifdef __BFLT16_MANT_DIG__
#undef __BFLT16_MANT_DIG__
#endif
