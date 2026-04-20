#include <check.h>

#include "s21_matrix.h"

// Вспомогательная функция для создания тестовой матрицы
void fill_matrix(s21_matrix *matrix, double values[]) {
  int k = 0;
  for (int i = 0; i < matrix->rows; i++) {
    for (int j = 0; j < matrix->columns; j++) {
      matrix->matrix[i][j] = values[k++];
    }
  }
}

// ==================== TESTS FOR s21_create_matrix ====================

START_TEST(test_create_matrix_valid) {
  s21_matrix result;
  int status = s21_create_matrix(3, 4, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_ptr_nonnull(result.matrix);
  ck_assert_int_eq(result.rows, 3);
  ck_assert_int_eq(result.columns, 4);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_create_matrix_invalid_rows) {
  s21_matrix result;
  int status = s21_create_matrix(0, 4, &result);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_create_matrix_invalid_columns) {
  s21_matrix result;
  int status = s21_create_matrix(3, -1, &result);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_create_matrix_null_result) {
  int status = s21_create_matrix(3, 4, NULL);
  ck_assert_int_eq(status, 1);
}
END_TEST

// ==================== TESTS FOR s21_remove_matrix ====================

START_TEST(test_remove_matrix_valid) {
  s21_matrix result;
  s21_create_matrix(3, 3, &result);
  s21_remove_matrix(&result);
  ck_assert_ptr_null(result.matrix);
  ck_assert_int_eq(result.rows, 0);
  ck_assert_int_eq(result.columns, 0);
}
END_TEST

START_TEST(test_remove_matrix_null) {
  s21_remove_matrix(NULL);
  ck_assert_int_eq(1, 1);
}
END_TEST

// ==================== TESTS FOR s21_eq_matrix ====================

START_TEST(test_eq_matrix_equal) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  double values[] = {1.0, 2.0, 3.0, 4.0};
  fill_matrix(&A, values);
  fill_matrix(&B, values);

  int status = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(status, SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_not_equal) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  double valuesA[] = {1.0, 2.0, 3.0, 4.0};
  double valuesB[] = {1.0, 2.0, 3.0, 5.0};
  fill_matrix(&A, valuesA);
  fill_matrix(&B, valuesB);

  int status = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(status, FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_different_size) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 2, &B);

  int status = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(status, FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_large_equal) {
  s21_matrix A, B;
  s21_create_matrix(10, 10, &A);
  s21_create_matrix(10, 10, &B);

  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      A.matrix[i][j] = (double)(i * 10 + j) / 100.0;
      B.matrix[i][j] = (double)(i * 10 + j) / 100.0;
    }
  }

  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_large_not_equal) {
  s21_matrix A, B;
  s21_create_matrix(10, 10, &A);
  s21_create_matrix(10, 10, &B);

  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      A.matrix[i][j] = (double)(i * 10 + j) / 100.0;
      B.matrix[i][j] = (double)(i * 10 + j) / 100.0 + 1.0;
    }
  }

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_3x3_equal) {
  s21_matrix A, B;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  double valuesA[9] = {1, 5, 6, 6, 0, 1, 90, -87, 0};
  double valuesB[9] = {1, 5, 6, 6, 0, 1, 90, -87, 0};
  fill_matrix(&A, valuesA);
  fill_matrix(&B, valuesB);

  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_3x3_not_equal) {
  s21_matrix A, B;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  double valuesA[9] = {85, -853, 0, 6, 23049, 1, 9, -87, 0};
  double valuesB[9] = {1, 2, 8, 6, 3, 1, 3081, -87, 0};
  fill_matrix(&A, valuesA);
  fill_matrix(&B, valuesB);

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_near_equal) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  double valuesA[4] = {1.0000001, 10.0000001, 12.0000001, 19.0000001};
  double valuesB[4] = {1.0000001, 10.0000009, 12.0000002, 19.0000005};
  fill_matrix(&A, valuesA);
  fill_matrix(&B, valuesB);

  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_near_not_equal) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  double valuesA[4] = {1.000001, 10.000001, 12.000001, 19.000001};
  double valuesB[4] = {1.000001, 10.000009, 12.000002, 19.000005};
  fill_matrix(&A, valuesA);
  fill_matrix(&B, valuesB);

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_zero_size) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.rows = 0;
  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
  A.rows = 2;
  A.columns = 0;
  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// ==================== TESTS FOR s21_sum_matrix ====================

START_TEST(test_sum_matrix_valid) {
  s21_matrix A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  double valuesA[] = {1.0, 2.0, 3.0, 4.0};
  double valuesB[] = {5.0, 6.0, 7.0, 8.0};
  fill_matrix(&A, valuesA);
  fill_matrix(&B, valuesB);

  int status = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result.matrix[0][0], 6.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 8.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], 10.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 12.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_sum_matrix_different_size) {
  s21_matrix A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 2, &B);

  int status = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(status, 2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// ==================== TESTS FOR s21_sub_matrix ====================

START_TEST(test_sub_matrix_valid) {
  s21_matrix A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  double valuesA[] = {5.0, 6.0, 7.0, 8.0};
  double valuesB[] = {1.0, 2.0, 3.0, 4.0};
  fill_matrix(&A, valuesA);
  fill_matrix(&B, valuesB);

  int status = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result.matrix[0][0], 4.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 4.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], 4.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 4.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// ==================== TESTS FOR s21_mult_number ====================

START_TEST(test_mult_number_valid) {
  s21_matrix A, result;
  s21_create_matrix(2, 2, &A);

  double valuesA[] = {1.0, 2.0, 3.0, 4.0};
  fill_matrix(&A, valuesA);

  int status = s21_mult_number(&A, 2.5, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result.matrix[0][0], 2.5, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 5.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], 7.5, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 10.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// ==================== TESTS FOR s21_mult_matrix ====================

START_TEST(test_mult_matrix_valid) {
  s21_matrix A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);

  double valuesA[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  double valuesB[] = {7.0, 8.0, 9.0, 10.0, 11.0, 12.0};
  fill_matrix(&A, valuesA);
  fill_matrix(&B, valuesB);

  int status = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result.matrix[0][0], 58.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 64.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], 139.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 154.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_mult_matrix_invalid_dimensions) {
  s21_matrix A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 2, &B);

  int status = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(status, 2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// ==================== TESTS FOR s21_transpose ====================

START_TEST(test_transpose_valid) {
  s21_matrix A, result;
  s21_create_matrix(2, 3, &A);

  double valuesA[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  fill_matrix(&A, valuesA);

  int status = s21_transpose(&A, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 4.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], 2.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 5.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][0], 3.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][1], 6.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// ==================== TESTS FOR s21_determinant ====================

START_TEST(test_determinant_1x1) {
  s21_matrix A;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.0;

  double result;
  int status = s21_determinant(&A, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result, 5.0, 1e-6);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_2x2) {
  s21_matrix A;
  s21_create_matrix(2, 2, &A);
  double values[] = {1.0, 2.0, 3.0, 4.0};
  fill_matrix(&A, values);

  double result;
  int status = s21_determinant(&A, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result, -2.0, 1e-6);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_3x3) {
  s21_matrix A;
  s21_create_matrix(3, 3, &A);
  double values[] = {6.0, 1.0, 1.0, 4.0, -2.0, 5.0, 2.0, 8.0, 7.0};
  fill_matrix(&A, values);

  double result;
  int status = s21_determinant(&A, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result, -306.0, 1e-6);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_zero) {
  s21_matrix A;
  s21_create_matrix(3, 3, &A);
  double values[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  fill_matrix(&A, values);

  double result;
  int status = s21_determinant(&A, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result, 0.0, 1e-6);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_non_square) {
  s21_matrix A;
  s21_create_matrix(2, 3, &A);

  double result;
  int status = s21_determinant(&A, &result);
  ck_assert_int_eq(status, 2);

  s21_remove_matrix(&A);
}
END_TEST

// ==================== TESTS FOR s21_calc_complements ====================

START_TEST(test_calc_complements_1x1) {
  s21_matrix A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.0;

  int status = s21_calc_complements(&A, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_calc_complements_2x2) {
  s21_matrix A, result;
  s21_create_matrix(2, 2, &A);
  double values[] = {1.0, 2.0, 3.0, 4.0};
  fill_matrix(&A, values);

  int status = s21_calc_complements(&A, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result.matrix[0][0], 4.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], -3.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], -2.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_calc_complements_3x3) {
  s21_matrix A, result;
  s21_create_matrix(3, 3, &A);
  double values[] = {1.0, 2.0, 3.0, 0.0, 4.0, 2.0, 5.0, 2.0, 1.0};
  fill_matrix(&A, values);

  int status = s21_calc_complements(&A, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result.matrix[0][0], 0.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 10.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][2], -20.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], 4.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], -14.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][2], 8.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][0], -8.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][1], -2.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][2], 4.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_calc_complements_non_square) {
  s21_matrix A, result;
  s21_create_matrix(2, 3, &A);

  int status = s21_calc_complements(&A, &result);
  ck_assert_int_eq(status, 2);

  s21_remove_matrix(&A);
}
END_TEST

// ==================== TESTS FOR s21_inverse_matrix ====================

START_TEST(test_inverse_matrix_1x1) {
  s21_matrix A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.0;

  int status = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result.matrix[0][0], 0.2, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_matrix_2x2) {
  s21_matrix A, result;
  s21_create_matrix(2, 2, &A);
  double values[] = {4.0, 7.0, 2.0, 6.0};
  fill_matrix(&A, values);

  int status = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result.matrix[0][0], 0.6, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], -0.7, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], -0.2, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 0.4, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_matrix_3x3) {
  s21_matrix A, result;
  s21_create_matrix(3, 3, &A);
  double values[] = {2.0, 5.0, 7.0, 6.0, 3.0, 4.0, 5.0, -2.0, -3.0};
  fill_matrix(&A, values);

  int status = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(status, 0);

  s21_matrix identity;
  s21_mult_matrix(&A, &result, &identity);

  ck_assert_double_eq_tol(identity.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(identity.matrix[0][1], 0.0, 1e-6);
  ck_assert_double_eq_tol(identity.matrix[0][2], 0.0, 1e-6);
  ck_assert_double_eq_tol(identity.matrix[1][0], 0.0, 1e-6);
  ck_assert_double_eq_tol(identity.matrix[1][1], 1.0, 1e-6);
  ck_assert_double_eq_tol(identity.matrix[1][2], 0.0, 1e-6);
  ck_assert_double_eq_tol(identity.matrix[2][0], 0.0, 1e-6);
  ck_assert_double_eq_tol(identity.matrix[2][1], 0.0, 1e-6);
  ck_assert_double_eq_tol(identity.matrix[2][2], 1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
  s21_remove_matrix(&identity);
}
END_TEST

START_TEST(test_inverse_matrix_singular) {
  s21_matrix A, result;
  s21_create_matrix(2, 2, &A);
  double values[] = {1.0, 2.0, 2.0, 4.0};
  fill_matrix(&A, values);

  int status = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(status, 2);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_non_square) {
  s21_matrix A, result;
  s21_create_matrix(2, 3, &A);

  int status = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(status, 2);

  s21_remove_matrix(&A);
}
END_TEST

// ==================== ADDITIONAL EDGE CASE TESTS ====================

START_TEST(test_edge_create_matrix_zero_rows) {
  s21_matrix result;
  int status = s21_create_matrix(0, 5, &result);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_edge_create_matrix_zero_cols) {
  s21_matrix result;
  int status = s21_create_matrix(5, 0, &result);
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_edge_remove_matrix_already_null) {
  s21_matrix A = {0};
  A.rows = 2;
  A.columns = 2;
  A.matrix = NULL;
  s21_remove_matrix(&A);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

START_TEST(test_edge_sum_matrix_result_not_initialized) {
  s21_matrix A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  int status = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_ptr_nonnull(result.matrix);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_edge_mult_number_result_not_initialized) {
  s21_matrix A, result;
  s21_create_matrix(2, 2, &A);
  int status = s21_mult_number(&A, 2.0, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_ptr_nonnull(result.matrix);
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_edge_mult_matrix_wrong_dimensions) {
  s21_matrix A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 2, &B);
  int status = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(status, 2);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_edge_determinant_null_result) {
  s21_matrix A;
  s21_create_matrix(2, 2, &A);
  int status = s21_determinant(&A, NULL);
  ck_assert_int_eq(status, 1);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_edge_calc_complements_non_square) {
  s21_matrix A, result;
  s21_create_matrix(2, 3, &A);
  int status = s21_calc_complements(&A, &result);
  ck_assert_int_eq(status, 2);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_edge_inverse_matrix_null_result) {
  s21_matrix A;
  s21_create_matrix(2, 2, &A);
  int status = s21_inverse_matrix(&A, NULL);
  ck_assert_int_eq(status, 1);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_edge_inverse_matrix_singular_3x3) {
  s21_matrix A, result;
  s21_create_matrix(3, 3, &A);
  double values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  fill_matrix(&A, values);
  int status = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(status, 2);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_edge_sum_matrix_with_null_operand) {
  s21_matrix A, result;
  s21_create_matrix(2, 2, &A);
  int status = s21_sum_matrix(&A, NULL, &result);
  ck_assert_int_eq(status, 1);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_edge_mult_matrix_with_null_operand) {
  s21_matrix A, result;
  s21_create_matrix(2, 2, &A);
  int status = s21_mult_matrix(&A, NULL, &result);
  ck_assert_int_eq(status, 1);
  s21_remove_matrix(&A);
}
END_TEST

// ==================== DESTRUCTIVE / STRESS TESTS ====================

// --- Extreme sizes (possible overflow) ---

START_TEST(test_create_matrix_extreme_large) {
  s21_matrix result;
  int status = s21_create_matrix(10000, 10000, &result);
  ck_assert_int_eq(status, OK);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_create_matrix_zero_dimensions) {
  s21_matrix result;
  int status = s21_create_matrix(0, 5, &result);
  ck_assert_int_eq(status, ARG_ERR);
  status = s21_create_matrix(5, 0, &result);
  ck_assert_int_eq(status, ARG_ERR);
}
END_TEST

// --- Corrupted matrices (NULL data pointer but non-zero rows/cols) ---
START_TEST(test_sum_matrix_with_corrupted_matrix) {
  s21_matrix A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  free(A.matrix[0]);
  A.matrix[0] = NULL;
  free(A.matrix);
  A.matrix = NULL;

  int status = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(status, ARG_ERR);

  s21_remove_matrix(&B);
}
END_TEST

// --- Null pointers where not expected ---

START_TEST(test_sum_matrix_both_null) {
  s21_matrix result;
  int status = s21_sum_matrix(NULL, NULL, &result);
  ck_assert_int_eq(status, ARG_ERR);
}
END_TEST

START_TEST(test_calc_complements_both_null) {
  int status = s21_calc_complements(NULL, NULL);
  ck_assert_int_eq(status, ARG_ERR);
}
END_TEST

START_TEST(test_mult_matrix_null_result_pointer) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  int status = s21_mult_matrix(&A, &B, NULL);
  ck_assert_int_eq(status, ARG_ERR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// --- Double free attempt ---

START_TEST(test_remove_s21_matrixwice) {
  s21_matrix A;
  s21_create_matrix(2, 2, &A);
  s21_remove_matrix(&A);
  // Второй вызов не должен падать
  s21_remove_matrix(&A);
  ck_assert_int_eq(1, 1);
}
END_TEST

// --- Inverse of singular matrix (edge) ---

START_TEST(test_inverse_matrix_zero_det_1x1) {
  s21_matrix A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 0.0;
  int status = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(status, CALC_ERR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_identity_3x3) {
  s21_matrix A, result;
  s21_create_matrix(3, 3, &A);
  double values[] = {1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0};
  fill_matrix(&A, values);
  int status = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(status, OK);
  // Обратная к единичной есть единичная
  ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][2], 1.0, 1e-6);
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// ==================== SUITE SETUP ====================

Suite *matrix_suite(void) {
  Suite *s = suite_create("S21_Matrix");

  // Create matrix tests
  TCase *tc_create = tcase_create("Create");
  tcase_add_test(tc_create, test_create_matrix_valid);
  tcase_add_test(tc_create, test_create_matrix_invalid_rows);
  tcase_add_test(tc_create, test_create_matrix_invalid_columns);
  tcase_add_test(tc_create, test_create_matrix_null_result);
  suite_add_tcase(s, tc_create);

  // Remove matrix tests
  TCase *tc_remove = tcase_create("Remove");
  tcase_add_test(tc_remove, test_remove_matrix_valid);
  tcase_add_test(tc_remove, test_remove_matrix_null);
  suite_add_tcase(s, tc_remove);

  // Eq matrix tests
  TCase *tc_eq = tcase_create("Eq");
  tcase_add_test(tc_eq, test_eq_matrix_equal);
  tcase_add_test(tc_eq, test_eq_matrix_not_equal);
  tcase_add_test(tc_eq, test_eq_matrix_different_size);
  tcase_add_test(tc_eq, test_eq_matrix_large_equal);
  tcase_add_test(tc_eq, test_eq_matrix_large_not_equal);
  tcase_add_test(tc_eq, test_eq_matrix_3x3_equal);
  tcase_add_test(tc_eq, test_eq_matrix_3x3_not_equal);
  tcase_add_test(tc_eq, test_eq_matrix_near_equal);
  tcase_add_test(tc_eq, test_eq_matrix_near_not_equal);
  tcase_add_test(tc_eq, test_eq_matrix_zero_size);
  suite_add_tcase(s, tc_eq);

  // Sum matrix tests
  TCase *tc_sum = tcase_create("Sum");
  tcase_add_test(tc_sum, test_sum_matrix_valid);
  tcase_add_test(tc_sum, test_sum_matrix_different_size);
  suite_add_tcase(s, tc_sum);

  // Sub matrix tests
  TCase *tc_sub = tcase_create("Sub");
  tcase_add_test(tc_sub, test_sub_matrix_valid);
  suite_add_tcase(s, tc_sub);

  // Mult number tests
  TCase *tc_mult_num = tcase_create("MultNumber");
  tcase_add_test(tc_mult_num, test_mult_number_valid);
  suite_add_tcase(s, tc_mult_num);

  // Mult matrix tests
  TCase *tc_mult_mat = tcase_create("MultMatrix");
  tcase_add_test(tc_mult_mat, test_mult_matrix_valid);
  tcase_add_test(tc_mult_mat, test_mult_matrix_invalid_dimensions);
  suite_add_tcase(s, tc_mult_mat);

  // Transpose tests
  TCase *tc_transpose = tcase_create("Transpose");
  tcase_add_test(tc_transpose, test_transpose_valid);
  suite_add_tcase(s, tc_transpose);

  // Determinant tests
  TCase *tc_det = tcase_create("Determinant");
  tcase_add_test(tc_det, test_determinant_1x1);
  tcase_add_test(tc_det, test_determinant_2x2);
  tcase_add_test(tc_det, test_determinant_3x3);
  tcase_add_test(tc_det, test_determinant_zero);
  tcase_add_test(tc_det, test_determinant_non_square);
  suite_add_tcase(s, tc_det);

  // Calc complements tests
  TCase *tc_comp = tcase_create("CalcComplements");
  tcase_add_test(tc_comp, test_calc_complements_1x1);
  tcase_add_test(tc_comp, test_calc_complements_2x2);
  tcase_add_test(tc_comp, test_calc_complements_3x3);
  tcase_add_test(tc_comp, test_calc_complements_non_square);
  suite_add_tcase(s, tc_comp);

  // Inverse matrix tests
  TCase *tc_inv = tcase_create("Inverse");
  tcase_add_test(tc_inv, test_inverse_matrix_1x1);
  tcase_add_test(tc_inv, test_inverse_matrix_2x2);
  tcase_add_test(tc_inv, test_inverse_matrix_3x3);
  tcase_add_test(tc_inv, test_inverse_matrix_singular);
  tcase_add_test(tc_inv, test_inverse_matrix_non_square);
  suite_add_tcase(s, tc_inv);

  // Edge cases
  TCase *tc_edge = tcase_create("EdgeCases");
  tcase_add_test(tc_edge, test_edge_create_matrix_zero_rows);
  tcase_add_test(tc_edge, test_edge_create_matrix_zero_cols);
  tcase_add_test(tc_edge, test_edge_remove_matrix_already_null);
  tcase_add_test(tc_edge, test_edge_sum_matrix_result_not_initialized);
  tcase_add_test(tc_edge, test_edge_mult_number_result_not_initialized);
  tcase_add_test(tc_edge, test_edge_mult_matrix_wrong_dimensions);
  tcase_add_test(tc_edge, test_edge_determinant_null_result);
  tcase_add_test(tc_edge, test_edge_calc_complements_non_square);
  tcase_add_test(tc_edge, test_edge_inverse_matrix_null_result);
  tcase_add_test(tc_edge, test_edge_inverse_matrix_singular_3x3);
  tcase_add_test(tc_edge, test_edge_sum_matrix_with_null_operand);
  tcase_add_test(tc_edge, test_edge_mult_matrix_with_null_operand);
  suite_add_tcase(s, tc_edge);

  // Destructive / Stress tests
  TCase *tc_destructive = tcase_create("Destructive");
  tcase_add_test(tc_destructive, test_create_matrix_extreme_large);
  tcase_add_test(tc_destructive, test_create_matrix_zero_dimensions);
  tcase_add_test(tc_destructive, test_sum_matrix_with_corrupted_matrix);
  tcase_add_test(tc_destructive, test_sum_matrix_both_null);
  tcase_add_test(tc_destructive, test_calc_complements_both_null);
  tcase_add_test(tc_destructive, test_mult_matrix_null_result_pointer);
  tcase_add_test(tc_destructive, test_remove_s21_matrixwice);
  tcase_add_test(tc_destructive, test_inverse_matrix_zero_det_1x1);
  tcase_add_test(tc_destructive, test_inverse_matrix_identity_3x3);
  suite_add_tcase(s, tc_destructive);

  return s;
}

int main(void) {
  int number_failed;
  Suite *s = matrix_suite();
  SRunner *sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? 0 : 1;
}