#include "s21_decimal.h"

int get_bit(s21_decimal num, int indx) {
  return (num.bits[indx / 32] & (1u << (indx % 32))) ? 1 : 0;
}

void set_bit(s21_decimal *val, int indx, int value) {
  if (val) {
    if (value) {
      val->bits[indx / 32] |= (1u << (indx % 32));
    } else {
      val->bits[indx / 32] &= ~(1u << (indx % 32));
    }
  }
}

int get_sign(s21_decimal val) { return get_bit(val, 127); }

void set_sign(s21_decimal *val, int sign) {
  if (val) {
    set_bit(val, 127, sign);
  }
}

int get_scale(s21_decimal val) { return (val.bits[3] >> 16) & 0xFF; }

void set_scale(s21_decimal *val, int scale) {
  if (val) {
    int sign = get_sign(*val);
    val->bits[3] &= ~(0xFF << 16);
    val->bits[3] |= (scale << 16);
    set_sign(val, sign);
  }
}

int normalize(s21_decimal *val1, s21_decimal *val2) {
  s21_error code = is_correct_decimal(*val1) || is_correct_decimal(*val2);
  if (!code) {
    int diff = 0;
    int new_scale;
    s21_decimal *smaller;
    s21_decimal *bigger;
    int scale1 = get_scale(*val1);
    int scale2 = get_scale(*val2);
    if (scale1 >= scale2) {
      diff = scale1 - scale2;
      smaller = val2;
      bigger = val1;
      new_scale = scale1;
    } else {
      diff = scale2 - scale1;
      smaller = val1;
      bigger = val2;
      new_scale = scale2;
    }
    for (int i = 0; i < diff; ++i) {
      s21_decimal prev = *smaller;
      int overflow = mul_by_10(smaller);
      if (overflow) {
        *smaller = prev;
        decimal_div_10(bigger);
        new_scale--;
      }
    }
    set_scale(smaller, new_scale);
    set_scale(bigger, new_scale);

  } else {
    code = WRONG_DECIMAL;
  }

  return code;
}

s21_error is_correct_decimal(s21_decimal val) {
  int scale = get_scale(val);
  s21_error code = 0;
  if (scale > MAX_SCALE) {
    code = TOO_SMALL;
  } else if ((val.bits[3] >> 1) & 0x7FFF || val.bits[3] & 0x7F00FFFF) {
    code = WRONG_DECIMAL;
  }
  return code;
}

int is_null_decimal(s21_decimal val) {
  return !(val.bits[0] || val.bits[1] || val.bits[2]);
}

void set_null_decimal(s21_decimal *val) {
  if (val != NULL) {
    for (int i = 0; i < 4; ++i) {
      val->bits[i] = 0;
    }
  }
}

s21_error mul_by_10(s21_decimal *val) {
  s21_error code = 0;
  if (val != NULL) {
    int overkill = 0;
    for (int i = 0; i < 3 && !code; ++i) {
      uint64_t result = val->bits[i];
      result *= 10;
      result += overkill;
      overkill = 0;
      if (result > UINT_MAX && i == 2) {
        code = TOO_LARGE;
        continue;
      }
      overkill = result / UINT_MAX_PLUS_ONE;
      result %= UINT_MAX_PLUS_ONE;

      val->bits[i] = (uint32_t)result;
    }
  }
  return code;
}

int decimal_add_digit(s21_decimal *dec, int digit) {
  s21_error code = 0;
  uint64_t val = (uint64_t)dec->bits[0] + digit;
  dec->bits[0] = (uint32_t)(val & 0xFFFFFFFF);
  uint64_t carry = val >> 32;
  for (int i = 1; i < 3 && carry != 0; i++) {
    val = (uint64_t)dec->bits[i] + carry;
    dec->bits[i] = (uint32_t)(val & 0xFFFFFFFF);
    carry = val >> 32;
  }
  if (carry != 0) code = OVERFLOW;
  return code;
}

uint32_t decimal_div_10(s21_decimal *value) {
  uint64_t rem = 0;
  for (int i = 2; i >= 0; i--) {
    uint64_t temp = (rem << 32) | value->bits[i];
    value->bits[i] = (uint32_t)(temp / 10);
    rem = temp % 10;
  }
  return (uint32_t)rem;
}

int decimal_to_string(char *str, s21_decimal *value) {
  char str_temp[30] = {0};
  int i = 0, len = 0;
  s21_decimal temp;
  temp.bits[0] = value->bits[0];
  temp.bits[1] = value->bits[1];
  temp.bits[2] = value->bits[2];
  while (!is_null_decimal(temp)) {
    uint32_t num = decimal_div_10(&temp);
    str_temp[i++] = '0' + num;
  }
  while (i > 0) {
    str[len++] = str_temp[--i];
  }
  str[len] = '\0';
  return len;
}

void string_to_decimal_trunk(const char *str, int len, int scale,
                             s21_decimal *result) {
  int len_fract = 0;
  len_fract = len - scale;
  for (int i = 0; i < len_fract; i++) {
    int digit = str[i] - '0';
    mul_by_10(result);
    decimal_add_digit(result, digit);
  }
}

bool is_divisible_by_10(const s21_decimal *val) {
  uint64_t rem = 0;
  for (int i = 2; i >= 0; --i) {
    uint64_t temp = (rem << 32) | (uint32_t)val->bits[i];
    rem = temp % 10;
  }
  return rem == 0;
}

void normalize_decimal(s21_decimal *val) {
  int scale = get_scale(*val);
  while (scale > 0 && is_divisible_by_10(val)) {
    decimal_div_10(val);
    --scale;
  }
  set_scale(val, scale);
}

s21_error add_with_carry(s21_big_decimal *res, int indx, uint64_t val) {
  s21_error code = 0;
  uint64_t sum = res->bits[indx] + val;
  res->bits[indx] = (uint32_t)sum;
  uint64_t carry = sum >> 32;
  for (int next_indx = indx + 1; next_indx < 8 && carry; ++next_indx) {
    sum = res->bits[next_indx] + carry;
    res->bits[next_indx] = (uint32_t)sum;
    carry = sum >> 32;
  }
  if (carry) {
    code = 1;
  }
  return code;
}
