#ifndef S21_MATRIX_HELPERS_H
#define S21_MATRIX_HELPERS_H

#include "s21_matrix.h"

int s21_check_matrix(s21_matrix *mtrx);
int s21_check_matrices_size(s21_matrix *A, s21_matrix *B);
void s21_subtract_coeff_from_row(double *matrix_row, double *pivot_row,
                                 double coeff, int row_len);
int s21_are_all_zeroes_under_pivot(s21_matrix *matrix, int starting_point,
                                   int column);
int s21_find_non_zero_element_index(s21_matrix *matrix, int starting_point,
                                    int column);
void s21_swap_rows(s21_matrix *matrix, int row_id_1, int row_id_2, int elems);
int s21_check_pivot(s21_matrix *A, double *pivot, int *sign, int pivot_row,
                    int column);
void s21_fill_minor_matrix(s21_matrix *A, s21_matrix *minor, int skip_row,
                           int skip_col);
int s21_check_square_matrix(s21_matrix *matrix);
int s21_invert_matrix(s21_matrix *matrix, double determinant);
int s21_copy_matrix(s21_matrix *src, s21_matrix *dst);

#endif