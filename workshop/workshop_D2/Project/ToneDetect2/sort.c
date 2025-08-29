/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sort.c
 *
 * Code generation for function 'sort'
 *
 */

/* Include files */
#include "sort.h"
#include "rt_nonfinite.h"
#include "sortIdx.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
void sort(double x[2048], int idx[2048])
{
  double xwork[2048];
  double x4[4];
  int iwork[2048];
  int b;
  int bLen;
  int b_b;
  int i1;
  int i2;
  int i3;
  int i4;
  int ib;
  int k;
  int nNaNs;
  int nNonNaN;
  int offset;
  short idx4[4];
  memset(&idx[0], 0, 2048U * sizeof(int));
  x4[0] = 0.0;
  idx4[0] = 0;
  x4[1] = 0.0;
  idx4[1] = 0;
  x4[2] = 0.0;
  idx4[2] = 0;
  x4[3] = 0.0;
  idx4[3] = 0;
  nNaNs = 0;
  ib = 0;
  for (k = 0; k < 2048; k++) {
    if (rtIsNaN(x[k])) {
      idx[2047 - nNaNs] = k + 1;
      xwork[2047 - nNaNs] = x[k];
      nNaNs++;
    } else {
      ib++;
      idx4[ib - 1] = (short)(k + 1);
      x4[ib - 1] = x[k];
      if (ib == 4) {
        double d;
        double d1;
        ib = k - nNaNs;
        if (x4[0] >= x4[1]) {
          i1 = 1;
          i2 = 2;
        } else {
          i1 = 2;
          i2 = 1;
        }
        if (x4[2] >= x4[3]) {
          i3 = 3;
          i4 = 4;
        } else {
          i3 = 4;
          i4 = 3;
        }
        d = x4[i1 - 1];
        d1 = x4[i3 - 1];
        if (d >= d1) {
          d = x4[i2 - 1];
          if (d >= d1) {
            bLen = i1;
            offset = i2;
            i1 = i3;
            i2 = i4;
          } else if (d >= x4[i4 - 1]) {
            bLen = i1;
            offset = i3;
            i1 = i2;
            i2 = i4;
          } else {
            bLen = i1;
            offset = i3;
            i1 = i4;
          }
        } else {
          d1 = x4[i4 - 1];
          if (d >= d1) {
            if (x4[i2 - 1] >= d1) {
              bLen = i3;
              offset = i1;
              i1 = i2;
              i2 = i4;
            } else {
              bLen = i3;
              offset = i1;
              i1 = i4;
            }
          } else {
            bLen = i3;
            offset = i4;
          }
        }
        idx[ib - 3] = idx4[bLen - 1];
        idx[ib - 2] = idx4[offset - 1];
        idx[ib - 1] = idx4[i1 - 1];
        idx[ib] = idx4[i2 - 1];
        x[ib - 3] = x4[bLen - 1];
        x[ib - 2] = x4[offset - 1];
        x[ib - 1] = x4[i1 - 1];
        x[ib] = x4[i2 - 1];
        ib = 0;
      }
    }
  }
  if (ib > 0) {
    signed char perm[4];
    perm[1] = 0;
    perm[2] = 0;
    perm[3] = 0;
    if (ib == 1) {
      perm[0] = 1;
    } else if (ib == 2) {
      if (x4[0] >= x4[1]) {
        perm[0] = 1;
        perm[1] = 2;
      } else {
        perm[0] = 2;
        perm[1] = 1;
      }
    } else if (x4[0] >= x4[1]) {
      if (x4[1] >= x4[2]) {
        perm[0] = 1;
        perm[1] = 2;
        perm[2] = 3;
      } else if (x4[0] >= x4[2]) {
        perm[0] = 1;
        perm[1] = 3;
        perm[2] = 2;
      } else {
        perm[0] = 3;
        perm[1] = 1;
        perm[2] = 2;
      }
    } else if (x4[0] >= x4[2]) {
      perm[0] = 2;
      perm[1] = 1;
      perm[2] = 3;
    } else if (x4[1] >= x4[2]) {
      perm[0] = 2;
      perm[1] = 3;
      perm[2] = 1;
    } else {
      perm[0] = 3;
      perm[1] = 2;
      perm[2] = 1;
    }
    for (k = 0; k < ib; k++) {
      i1 = ((k - nNaNs) - ib) + 2048;
      bLen = perm[k];
      idx[i1] = idx4[bLen - 1];
      x[i1] = x4[bLen - 1];
    }
  }
  i1 = (nNaNs >> 1) + 2048;
  for (k = 0; k <= i1 - 2049; k++) {
    ib = (k - nNaNs) + 2048;
    i2 = idx[ib];
    idx[ib] = idx[2047 - k];
    idx[2047 - k] = i2;
    x[ib] = xwork[2047 - k];
    x[2047 - k] = xwork[ib];
  }
  if (((unsigned int)nNaNs & 1U) != 0U) {
    bLen = i1 - nNaNs;
    x[bLen] = xwork[bLen];
  }
  memset(&iwork[0], 0, 2048U * sizeof(int));
  nNonNaN = 2048 - nNaNs;
  ib = 2;
  if (2048 - nNaNs > 1) {
    int nBlocks;
    nBlocks = (2048 - nNaNs) >> 8;
    if (nBlocks > 0) {
      for (b = 0; b < nBlocks; b++) {
        double b_xwork[256];
        short b_iwork[256];
        offset = (b << 8) - 1;
        for (b_b = 0; b_b < 6; b_b++) {
          int bLen2;
          int nPairs;
          bLen = 1 << (b_b + 2);
          bLen2 = bLen << 1;
          nPairs = 256 >> (b_b + 3);
          for (k = 0; k < nPairs; k++) {
            i2 = (offset + k * bLen2) + 1;
            for (i3 = 0; i3 < bLen2; i3++) {
              ib = i2 + i3;
              b_iwork[i3] = (short)idx[ib];
              b_xwork[i3] = x[ib];
            }
            i4 = 0;
            i1 = bLen;
            ib = i2 - 1;
            int exitg1;
            do {
              exitg1 = 0;
              ib++;
              if (b_xwork[i4] >= b_xwork[i1]) {
                idx[ib] = b_iwork[i4];
                x[ib] = b_xwork[i4];
                if (i4 + 1 < bLen) {
                  i4++;
                } else {
                  exitg1 = 1;
                }
              } else {
                idx[ib] = b_iwork[i1];
                x[ib] = b_xwork[i1];
                if (i1 + 1 < bLen2) {
                  i1++;
                } else {
                  ib -= i4;
                  for (i3 = i4 + 1; i3 <= bLen; i3++) {
                    i1 = ib + i3;
                    idx[i1] = b_iwork[i3 - 1];
                    x[i1] = b_xwork[i3 - 1];
                  }
                  exitg1 = 1;
                }
              }
            } while (exitg1 == 0);
          }
        }
      }
      ib = nBlocks << 8;
      i1 = 2048 - (nNaNs + ib);
      if (i1 > 0) {
        memset(&iwork[0], 0, 2048U * sizeof(int));
        merge_block(idx, x, ib, i1, 2, iwork, xwork);
      }
      ib = 8;
    }
    merge_block(idx, x, 0, 2048 - nNaNs, ib, iwork, xwork);
  }
  if ((nNaNs > 0) && (2048 - nNaNs > 0)) {
    for (k = 0; k < nNaNs; k++) {
      ib = (k - nNaNs) + 2048;
      xwork[k] = x[ib];
      iwork[k] = idx[ib];
    }
    for (k = nNonNaN; k >= 1; k--) {
      bLen = (nNaNs + k) - 1;
      x[bLen] = x[k - 1];
      idx[bLen] = idx[k - 1];
    }
    memcpy(&x[0], &xwork[0], (unsigned int)nNaNs * sizeof(double));
    memcpy(&idx[0], &iwork[0], (unsigned int)nNaNs * sizeof(int));
  }
}

/* End of code generation (sort.c) */
