// Dot product and FIR filter from NMSIS-DSP next to a plain loop
#include <riscv_math.h>

static q15_t a[256], b[256], out[256];
static q15_t coeffs[16], state[256 + 16];

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 256; i++) {
    a[i] = i * 50;
    b[i] = 10000 - i * 30;
  }
  for (int i = 0; i < 16; i++) coeffs[i] = 2048; // moving average
}

void loop() {
  uint32_t t = micros();
  int64_t loopSum = 0;
  for (int i = 0; i < 256; i++) loopSum += (int32_t)a[i] * b[i];
  uint32_t loopTime = micros() - t;

  t = micros();
  q63_t sum;
  riscv_dot_prod_q15(a, b, 256, &sum);
  uint32_t dotTime = micros() - t;

  riscv_fir_instance_q15 fir;
  riscv_fir_init_q15(&fir, 16, coeffs, state, 256);
  t = micros();
  riscv_fir_q15(&fir, a, out, 256);
  uint32_t firTime = micros() - t;

  Serial.print("dot product: ");
  Serial.print(sum == loopSum ? "correct, " : "WRONG, ");
  Serial.print(dotTime);
  Serial.print(" us, plain loop ");
  Serial.print(loopTime);
  Serial.print(" us; FIR filter: ");
  Serial.print(firTime);
  Serial.println(" us");
  delay(1000);
}
