#include "s21_matrix.h"
#include "s21_matrix_helpers.h"

int s21_sum_matrix(s21_matrix *A, s21_matrix *B, s21_matrix *result) {
  if (!s21_check_matrix(A) || !s21_check_matrix(B)) return ARG_ERR;
  if (!s21_check_matrices_size(A, B)) return CALC_ERR;

  int failed = s21_create_matrix(A->rows, A->columns, result);
  if (failed) return ARG_ERR;

  for (int r = 0; r < result->rows; r++) {
    for (int c = 0; c < result->columns; c++) {
      result->matrix[r][c] = A->matrix[r][c] + B->matrix[r][c];
    }
  }
  return OK;
}