#include "s21_decimal.h"

void s21_add_only_mantiss_big(s21_big_decimal value_1, s21_big_decimal value_2,
                              s21_big_decimal *result) {
  int overflow_bit = 0;
  for (int i = 0; i <= (maxdec_big(value_1, value_2) + 1); i++) {
    unsigned int result_bit =
        get_bit_big(value_1, i) + get_bit_big(value_2, i) + overflow_bit;
    unsigned int res = result_bit % 2;
    overflow_bit = result_bit / 2;
    set_bit_big(result, i, res);
  }
  set_scale_big(result, get_scale_big(value_1));
  set_sign_big(result, get_sign_big(value_1));
}

void s21_add_big(s21_big_decimal val_1, s21_big_decimal val_2,
                 s21_big_decimal *res) {
  bool sign_1 = get_sign_big(val_1), sign_2 = get_sign_big(val_2);
  if (sign_1 == sign_2) {
    s21_add_only_mantiss_big(val_1, val_2, res);
  } else if (sign_1 == 1) {
    set_sign_big(&val_1, 0);
    s21_sub_big(val_2, val_1, res);
  } else {
    set_sign_big(&val_2, 0);
    s21_sub_big(val_1, val_2, res);
  }
}

void s21_sub_big(s21_big_decimal value_1, s21_big_decimal value_2,
                 s21_big_decimal *result) {
  int sign_1 = get_sign_big(value_1), sign_2 = get_sign_big(value_2);
  if (sign_1 == 1 && sign_2 == 1) {
    set_sign_big(&value_2, 0);
    set_sign_big(&value_1, 0);
    s21_big_decimal tmp = value_1;
    value_1 = value_2;
    value_2 = tmp;
    sub_origin_big(value_1, value_2, result);
  } else if (sign_1 == 0 && sign_2 == 0) {
    sub_origin_big(value_1, value_2, result);
  } else if (sign_1 == 0 && sign_2 == 1) {
    set_sign_big(&value_2, 0);
    s21_add_big(value_1, value_2, result);
  } else if (sign_1 == 1 && sign_2 == 0) {
    set_sign_big(&value_2, 1);
    s21_add_big(value_1, value_2, result);
  }
}

void sub_origin_big(s21_big_decimal value_1, s21_big_decimal value_2,
                    s21_big_decimal *result) {
  int start_val = maxdec_big(value_1, value_2);
  reverse_big(&value_2, start_val);
  s21_add_only_mantiss_big(value_1, value_2, result);
  if (declen_big(*result) > start_val) {
    for (int i = 223; i >= 0; i--) {
      if (get_bit_big(*result, i)) {
        set_bit_big(result, i, 0);
        break;
      }
    }
    s21_big_decimal tmp = {{1, 0, 0, 0}};
    s21_add_only_mantiss_big(*result, tmp, result);
    set_sign_big(result, 0);
    set_scale_big(result, get_scale_big(value_1));
  } else {
    reverse_big(result, start_val);
    set_sign_big(result, 1);
    set_scale_big(result, get_scale_big(value_1));
  }
}

void normalization_big(s21_big_decimal *dec1, s21_big_decimal *dec2) {
  int exp1 = get_scale_big(*dec1);
  int exp2 = get_scale_big(*dec2);
  if (exp1 > exp2) {
    pow_to_ten_big(dec2, exp1 - exp2);
    set_scale_big(dec2, exp1);
  } else if (exp2 > exp1) {
    pow_to_ten_big(dec1, exp2 - exp1);
    set_scale_big(dec1, exp2);
  }
}

void pow_to_ten_big(s21_big_decimal *dec, int pow_count) {
  while (pow_count--) {
    // mul_10_shift_big(dec);
    s21_big_decimal tmp_start = *dec;
    shift_left_big(&tmp_start, 3);
    shift_left_big(dec, 1);
    s21_add_only_mantiss_big(tmp_start, *dec, dec);
  }
}

void shift_left_big(s21_big_decimal *dec, int count_shift) {
  unsigned memory = 0;
  for (int i = 0; i < 7; ++i) {
    unsigned temp = dec->bits[i];
    dec->bits[i] <<= count_shift;
    dec->bits[i] |= memory;
    memory = temp >> (32 - count_shift);
  }
}

int maxdec_big(s21_big_decimal dec1, s21_big_decimal dec2) {
  int len1 = declen_big(dec1), len2 = declen_big(dec2);
  int len = (len1 > len2) ? len1 : len2;
  return len;
}

int declen_big(s21_big_decimal dec) {
  int res = 1;
  for (int i = 223; i >= 0; i--) {
    if (get_bit_big(dec, i)) {
      res = i;
      break;
    }
  }
  return res;
}

void reverse_big(s21_big_decimal *dec, int len) {
  for (int i = len; i >= 0; i--) {
    if (get_bit_big(*dec, i) == 1)
      set_bit_big(dec, i, 0);
    else
      set_bit_big(dec, i, 1);
  }
}

int code_round_error(s21_big_decimal num, s21_decimal *res) {
  is_null_decimal(*res);
  s21_big_decimal remainder = {0};
  null_big_decimal(&remainder);
  int exit_code = 0;
  int flag = 0;
  int scale = get_scale_big(num);
  int pos = declen_big(num);
  while ((pos > (32 * 3) - 1 && scale > 0) || scale > 28) {
    remainder = divide_by_ten(&num);
    --scale;
    pos = declen_big(num);
    if ((pos > (32 * 3) - 1 && scale > 0) || scale > 28) {
      if (!is_null_decimal_big(remainder)) flag = 1;
    }
  }
  num = big_bank_rounding(remainder, num, flag);

  if (declen_big(num) > (32 * 3) - 1) {
    if (get_sign_big(num))
      exit_code = 2;
    else
      exit_code = 1;
  } else {
    for (int i = 0; i < 3; ++i) {
      res->bits[i] = num.bits[i];
    }
    set_scale(res, scale);
    set_sign(res, get_sign_big(num));
  }
  return exit_code;
}

s21_big_decimal big_bank_rounding(s21_big_decimal remainder,
                                  s21_big_decimal num, int flag) {
  s21_big_decimal five;
  null_big_decimal(&five);
  five.bits[0] = 5;
  s21_big_decimal one;
  null_big_decimal(&one);
  one.bits[0] = 1;
  switch (big_compare(remainder, five)) {
    case 1:
      s21_add_only_mantiss_big(num, one, &num);
      break;
    case 0: {
      if (flag)
        s21_add_only_mantiss_big(num, one, &num);
      else if (get_bit_big(num, 0))
        s21_add_only_mantiss_big(num, one, &num);
    } break;
  }
  return num;
}

s21_big_decimal divide_by_ten(s21_big_decimal *result) {  // waw
  unsigned long long overflow = 0;
  s21_big_decimal res;
  null_big_decimal(&res);
  for (int i = 6; i >= 0; i--) {
    unsigned long long save = (overflow << 32) | result->bits[i];
    result->bits[i] = (save / 10);
    overflow = save % 10;
  }
  res.bits[0] = overflow;
  return res;
}

int big_compare(s21_big_decimal num1, s21_big_decimal num2) {  // waw
  if (get_scale_big(num1) != get_scale_big(num2)) {
    normalization_big(&num1, &num2);
  }
  int result = 0;
  int sign1 = get_sign_big(num1);
  int sign2 = get_sign_big(num2);
  for (int i = 0; i < 7 && result == 0; ++i) {
    if ((unsigned)num1.bits[6 - i] > (unsigned)num2.bits[6 - i]) {
      result = (!sign1 ? 1 : -1);
    } else if ((unsigned)num1.bits[6 - i] < (unsigned)num2.bits[6 - i]) {
      result = (sign2 ? 1 : -1);
    } else if (!is_null_decimal_big(num1) && !is_null_decimal_big(num2)) {
      if (sign1 == 0 && sign2 == 1)
        result = 1;
      else if (sign1 == 1 && sign2 == 0)
        result = -1;
    }
  }
  return result;
}

void null_big_decimal(s21_big_decimal *num) {
  for (int i = 0; i < 8; ++i) {
    num->bits[i] = 0;
  }
}

int get_bit_big(s21_big_decimal value, int index) {
  int bits_no = index / 32, bits_ind = index % 32;
  return ((value.bits[bits_no] >> (bits_ind)) & 0x1);
}

void set_bit_big(s21_big_decimal *value, int index, int bit) {
  int bits_no = index / 32, bits_ind = index % 32;
  if (bit) {
    value->bits[bits_no] |= 1 << bits_ind;
  } else {
    value->bits[bits_no] &= ~(1 << bits_ind);
  }
}

int get_sign_big(s21_big_decimal value) { return get_bit_big(value, 255); }

void set_sign_big(s21_big_decimal *value, int sign) {
  set_bit_big(value, 255, sign);
}

int get_scale_big(s21_big_decimal value) { return value.bits[7] >> 16 & 0xFF; }

void set_scale_big(s21_big_decimal *value, int scale) {
  value->bits[7] &= 0x80000000;
  value->bits[7] |= scale << 16;
}

void decimal_to_big_decimal(s21_decimal value_1, s21_big_decimal *result) {
  for (int i = 0; i <= 95; i++) {
    set_bit_big(result, i, get_bit(value_1, i));
  }
  set_scale_big(result, get_scale(value_1));
  set_sign_big(result, get_sign(value_1));
}

void div_96_big(s21_big_decimal value_1, s21_big_decimal value_2,
                s21_big_decimal *result, s21_big_decimal *rem) {
  s21_big_decimal zero = {{0}};
  *result = zero;
  *rem = zero;
  int shift = declen_big(value_1) - declen_big(value_2);
  // printf("div_96_big: shift = %d\n", shift);
  s21_big_decimal divisor_shifted = shift_left_big_div(value_2, shift);
  s21_big_decimal dividend = value_1;
  for (int i = shift; i >= 0; i--) {
    if (s21_is_greater_or_equal_big(dividend, divisor_shifted)) {
      s21_sub_big(dividend, divisor_shifted, &dividend);
      set_bit_big(result, i, 1);
    }
    divisor_shifted = shift_right_big(divisor_shifted, 1);
  }
  *rem = dividend;
  rem->bits[7] = 0;
}

void mul_10_shift_big(s21_big_decimal *val) {
  s21_big_decimal temp1 = shift_left_big_div(*val, 3);  // val * 8
  s21_big_decimal temp2 = shift_left_big_div(*val, 1);  // val * 2
  s21_add_big(temp1, temp2, val);                       // val = val * 10
}

s21_big_decimal shift_left_big_div(s21_big_decimal value, int shift) {
  s21_big_decimal result = {{0}};
  if (shift <= 0) return value;
  if (shift >= 256) return result;  // все биты сдвинулись за пределы
  int word_shift = shift / 32;
  int bit_shift = shift % 32;
  for (int i = 7; i >= word_shift; i--) {
    unsigned int high_part = value.bits[i - word_shift] << bit_shift;
    unsigned int low_part = 0;
    if (bit_shift != 0 && i - word_shift - 1 >= 0) {
      low_part = value.bits[i - word_shift - 1] >> (32 - bit_shift);
    }
    result.bits[i] = high_part | low_part;
  }
  // Остальные слова слева обнуляем (они уже 0 из инициализации)
  return result;
}

int is_null_decimal_big(s21_big_decimal val) {
  int result = 1, end = 0;
  for (int i = 0; i < 7 && !end; i++) {
    if (val.bits[i] != 0) {
      end = 1;
      result = 0;
    }
  }
  return result;
}

s21_big_decimal shift_right_big(s21_big_decimal value, int shift) {
  s21_big_decimal result = {{0}};
  int word_shift = shift / 32;
  int bit_shift = shift % 32;
  for (int i = 0; i + word_shift <= 7; i++) {
    unsigned int low_part = value.bits[i + word_shift] >> bit_shift;
    unsigned int high_part = 0;
    if (bit_shift != 0 && i + word_shift + 1 <= 7) {
      high_part = value.bits[i + word_shift + 1] << (32 - bit_shift);
    }
    result.bits[i] = low_part | high_part;
  }
  return result;
}

int s21_is_greater_or_equal_big(s21_big_decimal value_1,
                                s21_big_decimal value_2) {
  int result = 1, end = 0;
  for (int i = 6; i >= 0 && !end; i--) {
    if (value_1.bits[i] > value_2.bits[i]) {
      result = 1;
      end = 1;
    }
    if (value_1.bits[i] < value_2.bits[i]) {
      result = 0;
      end = 1;
    }
  }
  return result;
}