#include "s21_matrix.h"
#include "s21_matrix_helpers.h"

int s21_eq_matrix(s21_matrix *A, s21_matrix *B) {
  int status = SUCCESS;

  if (A->rows == B->rows && A->columns == B->columns) {
    for (int r = 0; r < A->rows; r++) {
      for (int c = 0; c < A->columns; c++) {
        if (fabs(A->matrix[r][c] - B->matrix[r][c]) > 1e-6) status = FAILURE;
      }
    }
  } else {
    status = FAILURE;
  }

  return status;
}