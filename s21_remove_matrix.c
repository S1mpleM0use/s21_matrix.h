#include "s21_matrix.h"

void s21_remove_matrix(s21_matrix *A) {
  if (!A) {
    return;
  }

  if (A->matrix != NULL) {
    free(A->matrix[0]);
    free(A->matrix);
    A->matrix = NULL;
  }

  A->rows = 0;
  A->columns = 0;
}