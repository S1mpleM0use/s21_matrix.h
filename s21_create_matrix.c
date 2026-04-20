#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, s21_matrix* result) {
  if (rows <= 0 || columns <= 0) {
    return ARG_ERR;
  }
  if (!result) {
    return ARG_ERR;
  }

  double* data = (double*)calloc(rows * columns, sizeof(double));
  double** matrix = (double**)calloc(rows, sizeof(double*));

  for (int i = 0; i < rows; i++) {
    matrix[i] = data + i * columns;
  }
  result->matrix = matrix;
  result->rows = rows;
  result->columns = columns;

  return OK;
}