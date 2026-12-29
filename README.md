# NMSIS-CH32V

DSP and neural network functions for WCH's CH32V chips, as a PlatformIO and Arduino library. It combines two ports of
Arm's CMSIS-DSP and CMSIS-NN to RISC-V:

- DSP: [NMSIS](https://github.com/Nuclei-Software/NMSIS) 1.6.0 by Nuclei.
- Neural networks: [Qingke_RV_NN](https://github.com/openwch/Qingke_RV_NN) by WCH, commit `ee3a76b`. It is based on
  NMSIS-NN and tuned for the CH32V407/V467.

The **CH32V407 and CH32V467** have vector instructions, and the library uses them. Measured on a CH32V467 at 200 MHz,
compared to the same library without vector instructions, both with `-O3`:

| Function | Faster |
|---|---|
| Dot product q7 / q15 / q31 | 12.0x / 9.7x / 8.3x |
| Matrix multiplication q7 / q15 | 12.7x / 9.7x |
| FIR filter q15 / q31 | 4.5x / 5.8x |
| Complex FFT, 256 points, q15 / q31 | 3.4x / 1.5x |
| Convolution 3x3 / 1x1 / depthwise 3x3, s8 | 3.4x / 2.3x / 2.5x |
| Fully connected layer, s8 | 4.4x |
| Max / average pooling, s8 | 5.4x / 2.1x |
| Softmax, biquad filter | no gain |

There are no vector instructions for floating point on these chips: the `f32` functions work, but in software. On all
other CH32V chips the library works without vector instructions.

## PlatformIO

```ini
lib_deps = https://github.com/Community-PIO-CH32V/NMSIS-CH32V.git
```

Vector instructions are used where the platform compiles for them, see `board_build.march`.

## Arduino IDE

Download the repository as a ZIP file and add it with *Sketch > Include Library > Add .ZIP Library*. The Arduino core
compiles without vector instructions (`-march=rv32imac`), so there the functions work, but without the gains above.

## Use

```c
#include <riscv_math.h>        // DSP
#include <riscv_nnfunctions.h> // neural networks
```

The functions are those of [CMSIS-DSP](https://arm-software.github.io/CMSIS-DSP/latest/) and
[CMSIS-NN](https://arm-software.github.io/CMSIS-NN/latest/), with `riscv_` in place of `arm_`:
`arm_dot_prod_q15` is `riscv_dot_prod_q15`. The types of the neural network functions begin with `chmsis_nn_` in WCH's
code. The names of NMSIS-NN (`nmsis_nn_context`, `RISCV_NMSIS_NN_SUCCESS`, ...) work as well.

- The DSP results of the vector version can differ in the last digits because it rounds differently. The neural
  network functions tested give identical results.
- The FFT functions of the vector version have different buffer needs, see the comments in the headers.

## The freeze of the CH32V407/V467's core

The core freezes until the next interrupt when a result moves from a vector to an integer register (`vmv.x.s`,
`vcpop.m`, `vfirst.m`) while a vector load and a following vector instruction are still queued, and a normal load comes
soon after. `src/riscv_vector.h` has the assembler put a `fence` in front of every such move in the files of this library
and in files that include it.

PlatformIO's ch32v platform does the same for the whole program. If you compile with vector instructions in another
way, the rest of your program is not protected.

The library is always compiled without LTO (`library.json`): GCC 15 fails on vector intrinsics with `-flto`, which the
openwch Arduino core uses.

## Update

`NMSIS/` and `Qingke_RV_NN/` have unmodified files of the two libraries.
`python extras/update.py --dsp <NMSIS folder> --nn <Qingke_RV_NN folder>` takes over new versions (one or both) and
generates `src/` from them.

## License

Apache 2.0, like both libraries. See [LICENSE](LICENSE).
