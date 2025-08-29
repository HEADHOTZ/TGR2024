/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Freq.h
 *
 * Code generation for function 'Freq'
 *
 */

#ifndef FREQ_H
#define FREQ_H

/* Include files */
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
extern void Freq(const double X[4096], double Fs, double frequencies[2048],
                 double spectrum[2048], double top3[3]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (Freq.h) */
