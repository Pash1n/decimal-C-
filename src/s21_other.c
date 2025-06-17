#include "s21_decimal.h"

int s21_negate(s21_decimal value, s21_decimal *result) {
  s21_error code = is_correct_decimal(value) || !result;
  if (!code) {
    set_null_decimal(result);
    *result = value;
    get_sign(value) ? set_sign(result, 0) : set_sign(result, 1);
  }
  return code;
}

int s21_truncate(s21_decimal value, s21_decimal *result) {
  s21_error code = is_correct_decimal(value) || !result;
  if (!code) {
    int scale = 0;
    set_null_decimal(result);
    char str[30];
    str[0] = '\0';
    scale = get_scale(value);
    if (!scale)
      *result = value;
    else {
      int len = decimal_to_string(str, &value);
      string_to_decimal_trunk(str, len, scale, result);
    }
    set_sign(result, get_sign(value));
  }
  return code;
}

int s21_round(s21_decimal value, s21_decimal *result) {
  s21_error code = is_correct_decimal(value) || !result;
  if (!code) {
    s21_decimal temp = value;
    set_null_decimal(result);
    set_null_decimal(&temp);
    s21_decimal half = {{5}};
    set_scale(&half, 1);
    if (get_scale(value)) {
      if (get_sign(value)) {
        s21_sub(value, half, &temp);
      } else {
        s21_add(value, half, &temp);
      }
    } else {
      temp = value;
    }
    s21_truncate(temp, result);
  }
  return code;
}

int s21_floor(s21_decimal value, s21_decimal *result) {
  s21_error code = is_correct_decimal(value) || !result;
  if (!code) {
    s21_decimal temp = value;
    s21_decimal one = {{1}};
    if (get_scale(value)) {
      if (is_null_decimal(value)) {
        set_sign(&value, 0);
      }
      if (get_sign(value)) {
        s21_sub(value, one, &temp);
      }
    }
    s21_truncate(temp, result);
  }
  return code;
}
