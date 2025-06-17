#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#define MAX_SCALE 28
#define UINT_MAX_PLUS_ONE 4294967296  // MAX_UINT + 1
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  uint32_t bits[4];
} s21_decimal;

typedef struct s21_big_decimal {
  unsigned int bits[8];
} s21_big_decimal;

typedef enum {
  OK = 0,
  TOO_LARGE = 1,
  TOO_SMALL = 2,
  DIVISION_BY_ZERO = 3,
  WRONG_DECIMAL = 4,
  OVERFLOW = 5,
  OTHER_ERROR = 6
} s21_error;

// arithmetic

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

// compare

int s21_is_less(s21_decimal, s21_decimal);
int s21_is_less_or_equal(s21_decimal, s21_decimal);
int s21_is_greater(s21_decimal, s21_decimal);
int s21_is_greater_or_equal(s21_decimal, s21_decimal);
int s21_is_equal(s21_decimal, s21_decimal);
int s21_is_not_equal(s21_decimal, s21_decimal);

// convert

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

// other

int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);

// help_funcs

int get_bit(s21_decimal num, int indx);
void set_bit(s21_decimal *val, int indx, int value);
int get_sign(s21_decimal val);
void set_sign(s21_decimal *val, int sign);
int get_scale(s21_decimal val);
void set_scale(s21_decimal *val, int scale);
int normalize(s21_decimal *val1, s21_decimal *val2);
int is_null_decimal(s21_decimal val);
void set_null_decimal(s21_decimal *val);
s21_error mul_by_10(s21_decimal *val);
s21_error is_correct_decimal(s21_decimal val);
void print_binary(s21_decimal val);
void print_decimal_float(s21_decimal val);
int simple_add(s21_decimal val1, s21_decimal val2, s21_decimal *result);
int simple_sub(s21_decimal val1, s21_decimal val2, s21_decimal *result);
int abs_compare_first_less(s21_decimal val1, s21_decimal val2);
void string_to_decimal_trunk(const char *str, int len, int scale,
                             s21_decimal *result);
int decimal_to_string(char *str, s21_decimal *value);
uint32_t decimal_div_10(s21_decimal *value);
int decimal_add_digit(s21_decimal *dec, int digit);
void swap(s21_decimal *val1, s21_decimal *val2);
int abs_compare_first_less(s21_decimal val1, s21_decimal val2);
int first_digit_after_dot(s21_decimal *val, int scale);
int bank_round(s21_decimal val, s21_decimal *result);

// help_big_funcs

int get_bit_big(s21_big_decimal value, int index);
void set_bit_big(s21_big_decimal *value, int index, int bit);
int get_sign_big(s21_big_decimal value);
void set_sign_big(s21_big_decimal *value, int sign);
int get_scale_big(s21_big_decimal value);
void set_scale_big(s21_big_decimal *value, int scale);

// help_funcs

int s21_is_greater_big(s21_big_decimal value_1, s21_big_decimal value_2);
int s21_is_not_equal_big(s21_big_decimal value_1, s21_big_decimal value_2);
int s21_is_equal_big(s21_big_decimal value_1, s21_big_decimal value_2);
void decimal_to_big_decimal(s21_decimal value_1, s21_big_decimal *result);
void normalization_big(s21_big_decimal *dec1, s21_big_decimal *dec2);
void pow_to_ten_big(s21_big_decimal *dec, int pow_count);
void shift_left_big(s21_big_decimal *dec, int count_shift);
void print_big_binary(s21_big_decimal val);
int maxdec_big(s21_big_decimal dec1, s21_big_decimal dec2);
int declen_big(s21_big_decimal dec);
void reverse_big(s21_big_decimal *dec, int len);
int code_round_error(s21_big_decimal num, s21_decimal *res);
s21_big_decimal big_bank_rounding(s21_big_decimal remainder,
                                  s21_big_decimal num, int flag);
s21_big_decimal divide_by_ten(s21_big_decimal *result);
int big_compare(s21_big_decimal num1, s21_big_decimal num2);
// int is_big_zero(s21_big_decimal *num);
void null_big_decimal(s21_big_decimal *num);

// help_arithmetics

void s21_add_only_mantiss_big(s21_big_decimal value_1, s21_big_decimal value_2,
                              s21_big_decimal *result);
void s21_add_big(s21_big_decimal val_1, s21_big_decimal val_2,
                 s21_big_decimal *res);
void s21_sub_big(s21_big_decimal value_1, s21_big_decimal value_2,
                 s21_big_decimal *result);
void sub_origin_big(s21_big_decimal value_1, s21_big_decimal value_2,
                    s21_big_decimal *result);
void mul_10_shift(s21_decimal *val);
void print_big_decimal(const char *name_func, const char *variables_name,
                       s21_big_decimal val);
void print_decimal_str(const char *name_func, const char *variables_name,
                       s21_decimal val);
bool is_divisible_by_10(const s21_decimal *val);
void normalize_decimal(s21_decimal *val);

s21_decimal shift_left(s21_decimal value, int shift);
s21_decimal shift_right(s21_decimal value, int shift);
int is_null_decimal_big(s21_big_decimal val);
s21_big_decimal shift_left_big_div(s21_big_decimal value, int shift);
uint32_t decimal_div_10_big(s21_big_decimal *value);
void mul_10_shift_big(s21_big_decimal *val);
int get_highest_bit(s21_decimal value);
void div_96_big(s21_big_decimal value_1, s21_big_decimal value_2,
                s21_big_decimal *result, s21_big_decimal *rem);
s21_big_decimal shift_right_big(s21_big_decimal value, int shift);
int s21_is_greater_or_equal_big(s21_big_decimal value_1,
                                s21_big_decimal value_2);
s21_error add_with_carry(s21_big_decimal *res, int indx, uint64_t val);
double decimal_to_double(s21_decimal src);
#endif
