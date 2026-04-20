#include "s21_matrix.h"
#include "s21_matrix_helpers.h"

int s21_inverse_matrix(s21_matrix *A, s21_matrix *result) {
  if (!s21_check_matrix(A) || result == NULL) return ARG_ERR;
  if (A->rows != A->columns) return CALC_ERR;

  int status = OK;
  double det = 0.0;

  s21_matrix temp;
  status = s21_create_matrix(A->rows, A->columns, &temp);
  if (status == OK) {
    s21_copy_matrix(A, &temp);
    status = s21_determinant(&temp, &det);
    s21_remove_matrix(&temp);
  }

  // если определитель ноль - инвертировать невозможно
  if (status == OK && fabs(det) < 1e-9) {
    status = CALC_ERR;
  }

  if (status == OK) {
    // если матрица 1на1
    if (A->rows == 1) {
      status = s21_create_matrix(1, 1, result);
      if (status == OK) result->matrix[0][0] = 1.0 / A->matrix[0][0];
    } else {
      s21_matrix complements;
      status = s21_calc_complements(A, &complements);

      if (status == OK) {
        status = s21_transpose(&complements, result);
        s21_remove_matrix(&complements);
      }

      if (status == OK) {
        s21_invert_matrix(result, det);
      }
    }
  }

  return status;
}