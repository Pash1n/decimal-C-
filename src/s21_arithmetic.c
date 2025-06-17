#include "s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_error code = 0;
  s21_big_decimal val_1 = {0};
  s21_big_decimal val_2 = {0};
  s21_big_decimal res = {0};
  decimal_to_big_decimal(value_1, &val_1);
  decimal_to_big_decimal(value_2, &val_2);
  normalization_big(&val_1, &val_2);
  int sign_1 = get_sign_big(val_1), sign_2 = get_sign_big(val_2);
  if (sign_1 == sign_2) {
    s21_add_only_mantiss_big(val_1, val_2, &res);
  } else if (sign_1 == 1 && sign_2 == 0) {
    set_sign_big(&val_1, 0);
    s21_sub_big(val_2, val_1, &res);
  } else {
    set_sign_big(&val_2, 0);
    s21_sub_big(val_1, val_2, &res);
  }
  code = code_round_error(res, result);
  normalize_decimal(result);
  return code;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_error code = 0;
  s21_big_decimal val_1 = {0};
  s21_big_decimal val_2 = {0};
  s21_big_decimal res = {0};
  decimal_to_big_decimal(value_1, &val_1);
  decimal_to_big_decimal(value_2, &val_2);
  normalization_big(&val_1, &val_2);
  int sign_1 = get_sign_big(val_1), sign_2 = get_sign_big(val_2);
  if (sign_1 == 1 && sign_2 == 1) {
    set_sign_big(&val_2, 0);
    set_sign_big(&val_1, 0);
    s21_big_decimal tmp = val_1;
    val_1 = val_2;
    val_2 = tmp;
    sub_origin_big(val_1, val_2, &res);
  } else if (sign_1 == 0 && sign_2 == 0) {
    sub_origin_big(val_1, val_2, &res);
  } else if (sign_1 == 0 && sign_2 == 1) {
    set_sign_big(&val_2, 0);
    s21_add_big(val_1, val_2, &res);
  } else if (sign_1 == 1 && sign_2 == 0) {
    set_sign_big(&val_2, 1);
    s21_add_big(val_1, val_2, &res);
  }
  code = code_round_error(res, result);
  normalize_decimal(result);
  return code;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_error code = 0;
  int is_zero = 0;
  s21_big_decimal res = {{0}};
  set_null_decimal(result);
  code = is_correct_decimal(value_1) || is_correct_decimal(value_2);
  if (is_null_decimal(value_1) || is_null_decimal(value_2)) {
    set_null_decimal(result);
    set_scale(result, 0);
    set_sign(result, 0);
    is_zero = 1;
  }
  if (!code && !is_zero) {
    int new_scale = get_scale(value_1) + get_scale(value_2);
    for (int i = 0; i < 3; ++i) {
      for (int j = 0; j < 3 && !code; ++j) {
        uint64_t temp = (uint64_t)value_2.bits[i] * value_1.bits[j];
        code = add_with_carry(&res, i + j, temp);
      }
    }
    set_scale_big(&res, new_scale);
    set_sign_big(&res, get_sign(value_1) ^ get_sign(value_2));
    code = code_round_error(res, result);
    if (code) set_null_decimal(result);
  }
  normalize_decimal(result);

  return code;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int code = 0;
  set_null_decimal(result);
  code = is_correct_decimal(value_1) || is_correct_decimal(value_2);
  if (!code) {
    if (!is_null_decimal(value_2)) {
      int scale = 0;
      s21_big_decimal zero = {{0, 0, 0, 0, 0, 0, 0, 0}};
      s21_big_decimal val1 = zero, val2 = zero, result_big = zero,
                      result_temp = zero, rem = zero;
      decimal_to_big_decimal(value_1, &val1);
      decimal_to_big_decimal(value_2, &val2);
      set_sign_big(&val1, 0);
      set_sign_big(&val2, 0);
      int sign = get_sign(value_1) ^ get_sign(value_2);
      int scale1 = get_scale_big(val1);
      int scale2 = get_scale_big(val2);
      int diff_scale = scale1 - scale2;
      if (diff_scale > 0)
        for (int i = diff_scale; i > 0; i--) mul_10_shift_big(&val2);
      else
        for (int i = -diff_scale; i > 0; i--) mul_10_shift_big(&val1);
      set_scale_big(&val1, 0);
      set_scale_big(&val2, 0);
      if (s21_is_greater_or_equal_big(val1, val2)) {
        div_96_big(val1, val2, &result_temp, &rem);
        s21_add_big(result_big, result_temp, &result_big);
      } else
        rem = val1;
      while (!is_null_decimal_big(rem) && scale <= MAX_SCALE + 1) {
        while (s21_is_greater_or_equal_big(val2, rem) &&
               scale <= MAX_SCALE + 1) {
          scale++;
          mul_10_shift_big(&rem);
        }
        div_96_big(rem, val2, &result_temp, &rem);
        set_scale_big(&result_temp, scale);
        normalization_big(&result_big, &result_temp);
        s21_add_big(result_big, result_temp, &result_big);
      }
      set_sign_big(&result_big, sign);
      code = code_round_error(result_big, result);
      normalize_decimal(result);
    } else
      code = 3;
  }
  return code;
}