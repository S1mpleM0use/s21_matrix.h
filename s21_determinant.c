#include "s21_matrix.h"
#include "s21_matrix_helpers.h"

int s21_determinant(s21_matrix *A, double *result) {
  if (result == NULL) return ARG_ERR;
  if (!s21_check_matrix(A)) return ARG_ERR;
  if (!s21_check_square_matrix(A)) return CALC_ERR;

  int sign = 1;
  *result = 1.0;

  // gaussian_mutation
  int pivot_row = 0;
  int success_flag = 1;

  for (int column = 0;
       column < A->columns && success_flag && pivot_row < A->rows; column++) {
    double pivot = A->matrix[pivot_row][column];
    // checking if pivot is zero and swapping it with a row that has non-zero
    // element if it is
    success_flag = s21_check_pivot(A, &pivot, &sign, pivot_row, column);
    for (int r = pivot_row + 1; r < A->rows && success_flag; r++) {
      double coeff = A->matrix[r][column] / pivot;
      s21_subtract_coeff_from_row(A->matrix[r], A->matrix[pivot_row], coeff,
                                  A->columns);
    }
    pivot_row++;
  }

  if (!success_flag) {
    *result = 0.0;
  } else {
    for (int i = 0; i < A->rows; i++) {
      *result *= A->matrix[i][i];
    }
    *result *= sign;
  }

  return 0;
}