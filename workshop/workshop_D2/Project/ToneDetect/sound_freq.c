/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sound_freq.c
 *
 * Code generation for function 'sound_freq'
 *
 */

/* Include files */
#include "sound_freq.h"
#include "FFTImplementationCallback.h"
#include "abs.h"
#include "rt_nonfinite.h"
#include <string.h>

int comp(const void* a, const void* b) {
    // If a is smaller, positive value will be returned
    return (*(double*)a - *(double*)b);
}

/* Function to copy an array */
void copy_array(double original[], double copied[], int size) {
    for (int i = 0; i < size; ++i) {
        copied[i] = original[i];
    }
}

/* Function Definitions */
void sound_freq(const double X[4096], double spectrum[2048])
{
  creal_T yCol[4096];
  double dv[4096];

  int n = 2048; 
  double arr[n];

  copy_array(spectrum, arr, n);
  qsort(arr, n, sizeof(double), comp);
  
      // Sort the array using qsort
  for(int j =0 ; j<3;j++){    
    for (int i = 0; i < n; i++) {
      if(arr[j]==spectrum[i])
        printf("%d\n",i+1);
      }
    }

  c_FFTImplementationCallback_doH(X, yCol);
  b_abs(yCol, dv);
  memcpy(&spectrum[0], &dv[0], 2048U * sizeof(double));

}
