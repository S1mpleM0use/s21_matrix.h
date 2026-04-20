#include "s21_matrix.h"
#include "s21_matrix_helpers.h"

int s21_mult_matrix(s21_matrix *A, s21_matrix *B, s21_matrix *result) {
  if (!s21_check_matrix(A) || !s21_check_matrix(B)) return ARG_ERR;

  if (A->columns != B->rows) return CALC_ERR;

  int failed = s21_create_matrix(A->rows, B->columns, result);
  if (failed) return ARG_ERR;

  for (int rows_a = 0; rows_a < A->rows; rows_a++) {
    for (int columns_b = 0; columns_b < B->columns; columns_b++) {
      for (int k = 0; k < A->columns; k++) {
        result->matrix[rows_a][columns_b] +=
            A->matrix[rows_a][k] * B->matrix[k][columns_b];
      }
    }
  }
  return OK;
}