// Elsewhere __float128 is missing or has the format of long double.
// REQUIRES: x86_64-linux
// UNSUPPORTED: android
// RUN: %clang -fsanitize=float-cast-overflow %s -o %t && %run %t 2>&1 | FileCheck %s

// The formats the runtime cannot decode are reported as <unknown>.

#include <stdio.h>

int main(void) {
  volatile int v = 300;
  volatile unsigned char c;

  float f = v;
  // CHECK: {{.*}}cast-overflow-unknown-format.c:[[#@LINE+1]]:{{[0-9]+}}: runtime error: 300 is outside the range of representable values of type 'unsigned char'
  c = f;

  double d = v;
  // CHECK: {{.*}}cast-overflow-unknown-format.c:[[#@LINE+1]]:{{[0-9]+}}: runtime error: 300 is outside the range of representable values of type 'unsigned char'
  c = d;

  long double ld = v;
  // CHECK: {{.*}}cast-overflow-unknown-format.c:[[#@LINE+1]]:{{[0-9]+}}: runtime error: 300 is outside the range of representable values of type 'unsigned char'
  c = ld;

  _Float16 h = v;
  // CHECK: {{.*}}cast-overflow-unknown-format.c:[[#@LINE+1]]:{{[0-9]+}}: runtime error: <unknown> is outside the range of representable values of type 'unsigned char'
  c = h;

  __bf16 b = v;
  // CHECK: {{.*}}cast-overflow-unknown-format.c:[[#@LINE+1]]:{{[0-9]+}}: runtime error: <unknown> is outside the range of representable values of type 'unsigned char'
  c = b;

  __fp16 p = v;
  // CHECK: {{.*}}cast-overflow-unknown-format.c:[[#@LINE+1]]:{{[0-9]+}}: runtime error: <unknown> is outside the range of representable values of type 'unsigned char'
  c = p;

  __float128 q = v;
  // CHECK: {{.*}}cast-overflow-unknown-format.c:[[#@LINE+1]]:{{[0-9]+}}: runtime error: <unknown> is outside the range of representable values of type 'unsigned char'
  c = q;

  puts("done");
  // CHECK: done
  return 0;
}
