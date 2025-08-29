/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Freq.c
 *
 * Code generation for function 'Freq'    
 *
 */

/* Include files */
#include "Freq.h"
#include "FFTImplementationCallback.h"
#include "abs.h"
#include "rt_nonfinite.h"
#include "sort.h"
#include "validate_print_arguments.h"
#include <stdio.h>
#include <string.h>

/* Function Definitions */
void Freq(const double X[4096], double Fs, double frequencies[2048],
          double spectrum[2048], double top3[3])
{
  static creal_T yCol[4096];
  double dv[4096];
  double y[2048];
  double b;
  int i;
  /*  Sampling frequency in Hz */
  /*  Compute the FFT of the signal */
  /*  Compute the FFT */
  /*  Compute the magnitude (absolute value) */
  c_FFTImplementationCallback_doH(X, yCol);
  b_abs(yCol, dv);
  /*  Take the first half of the spectrum */
  /*  Frequency vector for positive frequencies */
  b = Fs / 4096.0;
  for (i = 0; i < 2048; i++) {
    spectrum[i] = dv[i];
    frequencies[i] = (double)i * b;
  }
  double validatedHoleFilling[3];
  int iidx[2048];
  /*  Frequency axis */
  /*  Find the top 3 maximum magnitudes and their corresponding frequencies */
  c_FFTImplementationCallback_doH(X, yCol);
  b_abs(yCol, dv);
  memcpy(&y[0], &dv[0], 2048U * sizeof(double));
  sort(y, iidx);
  /*  Sort in descending order */
  top3[0] = y[0];
  top3[1] = y[1];
  top3[2] = y[2];
  /*  Top 3 magnitudes */
  /*  Corresponding frequencies */
  /*  Output the top 3 max values (using printf instead of disp) */
  validate_print_arguments(1.0, frequencies[iidx[0] - 1], y[0],
                           validatedHoleFilling);
  printf("Top %f - Frequency: %.2f Hz, Magnitude: %.4f\n",
         validatedHoleFilling[0], validatedHoleFilling[1],
         validatedHoleFilling[2]);
  fflush(stdout);
  validate_print_arguments(2.0, frequencies[iidx[1] - 1], y[1],
                           validatedHoleFilling);
  printf("Top %f - Frequency: %.2f Hz, Magnitude: %.4f\n",
         validatedHoleFilling[0], validatedHoleFilling[1],
         validatedHoleFilling[2]);
  fflush(stdout);
  validate_print_arguments(3.0, frequencies[iidx[2] - 1], y[2],
                           validatedHoleFilling);
  printf("Top %f - Frequency: %.2f Hz, Magnitude: %.4f\n",
         validatedHoleFilling[0], validatedHoleFilling[1],
         validatedHoleFilling[2]);
  fflush(stdout);
}

/* End of code generation (Freq.c) */
