#include "s21_matrix_helpers.h"

int s21_check_matrix(s21_matrix *mtrx) {
  if (mtrx == NULL || mtrx->matrix == NULL || mtrx->matrix[0] == NULL) {
    return FAILURE;
  }
  if (mtrx->columns <= 0 || mtrx->rows <= 0) {
    return FAILURE;
  }
  return SUCCESS;
}

int s21_check_matrices_size(s21_matrix *A, s21_matrix *B) {
  if (A == NULL || B == NULL) return FAILURE;
  if (A->rows != B->rows || A->columns != B->columns) return FAILURE;
  return SUCCESS;
}

void s21_subtract_coeff_from_row(double *matrix_row, double *pivot_row,
                                 double coeff, int row_len) {
  if (matrix_row == NULL || fabs(coeff) < 1e-9) {
    return;
  }
  for (int i = 0; i < row_len; i++) {
    matrix_row[i] -= coeff * pivot_row[i];
  }
}

int s21_are_all_zeroes_under_pivot(s21_matrix *matrix, int starting_point,
                                   int column) {
  for (int i = starting_point + 1; i < matrix->rows; i++) {
    if (fabs(matrix->matrix[i][column]) > 1e-9) {
      return 0;
    }
  }
  return 1;
}

int s21_find_non_zero_element_index(s21_matrix *matrix, int starting_point,
                                    int column) {
  for (int i = starting_point + 1; i < matrix->rows; i++) {
    if (fabs(matrix->matrix[i][column]) > 1e-9) {
      return i;
    }
  }
  return -1;
}

void s21_swap_rows(s21_matrix *matrix, int row_id_1, int row_id_2, int elems) {
  for (int i = 0; i < elems; i++) {
    double temp = 0;
    temp = matrix->matrix[row_id_1][i];
    matrix->matrix[row_id_1][i] = matrix->matrix[row_id_2][i];
    matrix->matrix[row_id_2][i] = temp;
  }
}

int s21_check_pivot(s21_matrix *A, double *pivot, int *sign, int pivot_row,
                    int column) {
  if (fabs(*pivot) < 1e-9) {
    if (s21_are_all_zeroes_under_pivot(A, pivot_row, column)) {
      return 0;
    } else {
      int swap_candidate_index =
          s21_find_non_zero_element_index(A, pivot_row, column);
      s21_swap_rows(A, swap_candidate_index, pivot_row, A->columns);
      *sign *= -1;
      *pivot = A->matrix[pivot_row][column];
    }
  }
  return 1;
}

void s21_fill_minor_matrix(s21_matrix *A, s21_matrix *minor, int skip_row,
                           int skip_col) {
  int mi = 0;
  for (int i = 0; i < A->rows; i++) {
    if (i == skip_row) continue;
    int mj = 0;
    for (int j = 0; j < A->columns; j++) {
      if (j == skip_col) continue;
      minor->matrix[mi][mj] = A->matrix[i][j];
      mj++;
    }
    mi++;
  }
}

int s21_check_square_matrix(s21_matrix *matrix) {
  if (matrix->rows != matrix->columns) return 0;
  return 1;
}

int s21_invert_matrix(s21_matrix *matrix, double determinant) {
  for (int r = 0; r < matrix->rows; r++) {
    for (int c = 0; c < matrix->columns; c++) {
      matrix->matrix[r][c] /= determinant;
    }
  }
  return 1;
}

int s21_copy_matrix(s21_matrix *src, s21_matrix *dst) {
  if (!s21_check_matrix(src) || !s21_check_matrix(dst)) return 0;
  if (!s21_check_matrices_size(src, dst)) return 0;

  for (int r = 0; r < src->rows; r++) {
    for (int c = 0; c < src->columns; c++) {
      dst->matrix[r][c] = src->matrix[r][c];
    }
  }
  return 1;
}