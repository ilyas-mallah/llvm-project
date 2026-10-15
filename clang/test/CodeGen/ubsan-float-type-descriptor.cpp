// RUN: %clang_cc1 -triple x86_64-linux-gnu -fsanitize=float-cast-overflow,null -emit-llvm -o - %s | FileCheck %s --check-prefixes=CHECK,X86
// RUN: %clang_cc1 -triple aarch64-linux-gnu -fsanitize=float-cast-overflow,null -emit-llvm -o - %s | FileCheck %s

// The runtime decodes only the float, double and long double formats, so other
// floating-point types, complex ones included, get an unknown type descriptor.

unsigned char from_float(float f) {
  // CHECK: constant { i16, i16, [8 x i8] } { i16 1, i16 32, [8 x i8] c"'float'\00" }
  return f;
}

unsigned char from_double(double d) {
  // CHECK: constant { i16, i16, [9 x i8] } { i16 1, i16 64, [9 x i8] c"'double'\00" }
  return d;
}

unsigned char from_long_double(long double ld) {
  // CHECK: constant { i16, i16, [14 x i8] } { i16 1, i16 128, [14 x i8] c"'long double'\00" }
  return ld;
}

unsigned char from_float16(_Float16 h) {
  // CHECK: constant { i16, i16, [11 x i8] } { i16 -1, i16 0, [11 x i8] c"'_Float16'\00" }
  return h;
}

unsigned char from_bfloat16(__bf16 b) {
  // CHECK: constant { i16, i16, [9 x i8] } { i16 -1, i16 0, [9 x i8] c"'__bf16'\00" }
  return b;
}

unsigned char from_fp16(__fp16 *p) {
  // CHECK: constant { i16, i16, [9 x i8] } { i16 -1, i16 0, [9 x i8] c"'__fp16'\00" }
  return *p;
}

#ifdef __SIZEOF_FLOAT128__
unsigned char from_float128(__float128 q) {
  // X86: constant { i16, i16, [13 x i8] } { i16 -1, i16 0, [13 x i8] c"'__float128'\00" }
  return q;
}
#endif

void bind_complex(_Complex float *p) {
  // CHECK: constant { i16, i16, [23 x i8] } { i16 -1, i16 0, [23 x i8] c"'const _Complex float'\00" }
  const _Complex float &r = *p;
}
