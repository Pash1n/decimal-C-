
#include <stdio.h>

#include "s21_decimal.h"

int s21_is_equal(s21_decimal num1, s21_decimal num2) {
  int result = 0;
  normalize(&num1, &num2);
  if (is_null_decimal(num1) && is_null_decimal(num2)) {
    result = 1;
  }
  if (!result) {
    result = 1;
    int stop = 0;
    for (int i = 0; i < 4 && !stop; ++i) {
      if (num1.bits[i] != num2.bits[i]) {
        result = 0;
        stop = 1;
      }
    }
  }
  return result;
}

int s21_is_less(s21_decimal val1, s21_decimal val2) {
  int result = 0;
  normalize(&val1, &val2);
  if (!s21_is_equal(val1, val2)) {
    if (get_sign(val1) < get_sign(val2)) {
      result = 0;
    } else if (get_sign(val1) > get_sign(val2)) {
      result = 1;
    } else {
      int stop = 0;
      for (int i = 2; i >= 0 && !stop; --i) {
        if (val1.bits[i] < val2.bits[i]) {
          result = 1;
          stop = 1;
        } else if (val1.bits[i] > val2.bits[i]) {
          result = 0;
          stop = 1;
        }
      }
    }
    result ^= (get_sign(val1) && get_sign(val2));
  }

  return result;
}

int s21_is_not_equal(s21_decimal val1, s21_decimal val2) {
  return !s21_is_equal(val1, val2);
}

int s21_is_less_or_equal(s21_decimal val1, s21_decimal val2) {
  return s21_is_less(val1, val2) || s21_is_equal(val1, val2);
}

int s21_is_greater(s21_decimal val1, s21_decimal val2) {
  return !(s21_is_less(val1, val2) || s21_is_equal(val1, val2));
}

int s21_is_greater_or_equal(s21_decimal val1, s21_decimal val2) {
  return !(s21_is_less(val1, val2)) || s21_is_equal(val1, val2);
}
