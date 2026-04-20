#include "s21_matrix.h"
#include "s21_matrix_helpers.h"

int s21_transpose(s21_matrix *A, s21_matrix *result) {
  if (!s21_check_matrix(A)) return ARG_ERR;

  int failed = s21_create_matrix(A->columns, A->rows, result);
  if (failed) return ARG_ERR;

  for (int columns_a = 0; columns_a < A->columns; columns_a++) {
    for (int rows_a = 0; rows_a < A->rows; rows_a++) {
      result->matrix[columns_a][rows_a] = A->matrix[rows_a][columns_a];
    }
  }
  return OK;
}