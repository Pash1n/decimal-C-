#include "s21_decimal.h"

double decimal_to_double(s21_decimal src) {
  return (double)src.bits[0] + (double)src.bits[1] * pow(2.0, 32) +
         (double)src.bits[2] * pow(2.0, 64);
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  s21_error code = 0;
  if (dst) {
    *dst = 0;
    double num = decimal_to_double(src);
    int scale = get_scale(src);
    int sign = get_sign(src);
    if (scale > 0) {
      num /= pow(10.0, scale);
    }
    if (sign) {
      num *= -1;
    }
    if (num < FLT_MAX) {
      *dst = (float)num;
    }
  } else {
    code = WRONG_DECIMAL;
  }
  return code;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int scale = get_scale(src);
  int sign = get_sign(src);
  s21_error code = 0;
  s21_decimal cp_src = src;
  set_sign(&cp_src, 0);
  s21_decimal max_int = {{2147483648, 0, 0, 0}};
  code = !(s21_is_less(cp_src, max_int) ||
           (s21_is_equal(cp_src, max_int) && sign));
  if (!code) {
    double temp = decimal_to_double(src);
    if (scale > 0) {
      temp /= pow(10.0, scale);
    }
    if (sign) {
      temp *= -1;
    }
    *dst = (int)temp;
  } else {
    *dst = 0;
  }
  return code;
}

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  s21_error code = 0;
  if (dst) {
    if (src == 0) {
      set_null_decimal(dst);
    } else {
      int sign = src < 0;
      set_null_decimal(dst);
      dst->bits[0] = sign ? -src : src;
      set_sign(dst, sign);
    }
  }
  return code;
}

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  s21_error code = 0;
  if (dst) {
    s21_big_decimal temp = {{0}};
    int scale = 0;
    int sign = src < 0;
    char *end_ptr;
    char float_str[20] = {'\0'};
    char mantiss[20] = {'\0'};
    char *float_str_ptr = float_str;
    char *mantiss_ptr = mantiss;
    sprintf(float_str, "%e", src);
    const char *scale_str = strchr(float_str, 'e') + 1;
    scale = 6 - strtol(scale_str, &end_ptr, 10);
    if (scale < 35) {
      int zeros = 0;
      if (scale <= 0) {
        zeros = scale * -1;
        scale = 0;
      }
      for (int i = 0; i < 9; ++i) {
        if (*float_str_ptr != '.' && *float_str_ptr != '-') {
          *mantiss_ptr++ = *float_str_ptr;
        }
        float_str_ptr++;
      }
      set_null_decimal(dst);
      dst->bits[0] = strtol(mantiss, &end_ptr, 10);
      if (scale > 28) {
        decimal_to_big_decimal(*dst, &temp);
        set_null_decimal(dst);
        set_scale_big(&temp, scale);
        set_sign_big(&temp, scale);
        code = code_round_error(temp, dst);
      } else {
        for (int i = 0; i < zeros; ++i) {
          code = mul_by_10(dst);
        }

        set_scale(dst, scale);
        set_sign(dst, sign);
      }
      normalize_decimal(dst);
    } else {
      code = TOO_LARGE;
    }
  } else {
    code = WRONG_DECIMAL;
  }
  return code;
}
