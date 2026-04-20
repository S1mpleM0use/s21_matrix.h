#include "s21_matrix.h"
#include "s21_matrix_helpers.h"

int s21_mult_number(s21_matrix *A, double number, s21_matrix *result) {
  if (!s21_check_matrix(A)) return ARG_ERR;

  int failed = s21_create_matrix(A->rows, A->columns, result);
  if (failed) return ARG_ERR;

  for (int r = 0; r < result->rows; r++) {
    for (int c = 0; c < result->columns; c++) {
      result->matrix[r][c] = A->matrix[r][c] * number;
    }
  }
  return OK;
}