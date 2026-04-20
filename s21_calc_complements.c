#include "s21_matrix.h"
#include "s21_matrix_helpers.h"

int s21_calc_complements(s21_matrix *A, s21_matrix *result) {
  if (!s21_check_matrix(A)) return ARG_ERR;
  if (!s21_check_square_matrix(A)) return CALC_ERR;

  int failed = s21_create_matrix(A->rows, A->columns, result);
  if (failed) return ARG_ERR;

  int n = A->rows;
  if (n == 1) {
    result->matrix[0][0] = 1;
    return OK;
  }

  for (int r = 0; r < n; r++) {
    for (int c = 0; c < n; c++) {
      s21_matrix minor_matrix;
      double minor = 0.0;
      s21_create_matrix(n - 1, n - 1, &minor_matrix);
      s21_fill_minor_matrix(A, &minor_matrix, r, c);
      s21_determinant(&minor_matrix, &minor);
      result->matrix[r][c] = ((r + c) % 2 == 0 ? 1 : -1) * minor;
      s21_remove_matrix(&minor_matrix);
    }
  }
  return OK;
}