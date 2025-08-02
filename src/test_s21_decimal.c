#include <check.h>
#include <limits.h>

#include "s21_decimal.h"

START_TEST(test_get_set_sign) {
  s21_decimal v = {{0, 0, 0, 0}};
  ck_assert_int_eq(get_sign(&v), 0);
  set_sign(&v, 1);
  ck_assert_int_eq(get_sign(&v), 1);
  set_sign(&v, 0);
  ck_assert_int_eq(get_sign(&v), 0);
}
END_TEST

START_TEST(test_get_set_scale) {
  s21_decimal v = {{0, 0, 0, 0}};
  ck_assert_int_eq(get_scale(&v), 0);
  set_scale(&v, 10);
  ck_assert_int_eq(get_scale(&v), 10);
  set_scale(&v, -5);
  ck_assert_int_eq(get_scale(&v), 0);
  set_scale(&v, 100);
  ck_assert_int_eq(get_scale(&v), 28);
}
END_TEST

START_TEST(test_clear_service_bits) {
  s21_decimal v = {{0, 0, 0, 0}};
  v.bits[3] = 0xFFFFFFFF;
  set_scale(&v, 5);
  set_sign(&v, 1);
  clear_service_bits(&v);
  ck_assert_int_eq((v.bits[3] & ~0x80FF0000), 0);
  ck_assert_int_eq(get_scale(&v), 5);
  ck_assert_int_eq(get_sign(&v), 1);
}
END_TEST

START_TEST(test_is_zero_and_decimal_zero) {
  s21_decimal v = {{1, 0, 0, 0}};
  ck_assert_int_eq(is_zero(v), 0);
  decimal_zero(&v);
  ck_assert_int_eq(is_zero(v), 1);
  ck_assert_int_eq(get_scale(&v), 0);
  ck_assert_int_eq(get_sign(&v), 0);
}
END_TEST

START_TEST(test_get_set_bit) {
  s21_decimal v = {{0, 0, 0, 0}};
  set_bit(&v, 0, 1);
  ck_assert_int_eq(get_bit(&v, 0), 1);
  set_bit(&v, 0, 0);
  ck_assert_int_eq(get_bit(&v, 0), 0);
  set_bit(&v, 33, 1);
  ck_assert_int_eq(get_bit(&v, 33), 1);
}
END_TEST

START_TEST(test_shifts) {
  s21_decimal v = {{1, 0, 0, 0}};
  int overflow = s21_shift_left(&v);
  ck_assert_int_eq(overflow, 0);
  ck_assert_int_eq(v.bits[0], 2);
  int lost = s21_shift_right(&v);
  ck_assert_int_eq(lost, 0);
  ck_assert_int_eq(v.bits[0], 1);
  v.bits[2] = 0x80000000;
  overflow = s21_shift_left(&v);
  ck_assert_int_eq(overflow, 1);
}
END_TEST

START_TEST(test_s21_compare_abs) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  ck_assert_int_eq(s21_compare_abs(a, b), 1);
  ck_assert_int_eq(s21_compare_abs(b, a), -1);
  s21_decimal c = {{10, 0, 0, 0}};
  ck_assert_int_eq(s21_compare_abs(a, c), 0);
  set_sign(&c, 1);
  ck_assert_int_eq(s21_compare_abs(a, c), 0);
  set_scale(&a, 1);
  s21_decimal b_scaled = b;
  s21_mul_by_ten(&b_scaled);
  set_scale(&b_scaled, 1);
  ck_assert_int_eq(s21_compare_abs(a, b_scaled), 0);
}
END_TEST

START_TEST(test_s21_mul_by_ten) {
  s21_decimal v = {{1, 0, 0, 0}};
  int err = s21_mul_by_ten(&v);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(v.bits[0], 10);
  v.bits[0] = 0xFFFFFFFF;
  v.bits[1] = 0xFFFFFFFF;
  v.bits[2] = 0xFFFFFFFF;
  err = s21_mul_by_ten(&v);
  ck_assert_int_eq(err, 1);
}
END_TEST

START_TEST(test_s21_normalize) {
  s21_decimal a = {{1, 0, 0, 0}};
  set_scale(&a, 0);
  s21_decimal b = {{2, 0, 0, 0}};
  set_scale(&b, 2);
  s21_normalize(&a, &b);
  ck_assert_int_eq(get_scale(&a), get_scale(&b));
}
END_TEST

START_TEST(test_s21_bank_round) {
  s21_decimal v;
  decimal_zero(&v);
  v.bits[0] = 25;
  set_scale(&v, 1);
  s21_decimal out;
  int err = s21_bank_round(v, &out);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(out.bits[0], 2);
  ck_assert_int_eq(get_scale(&out), 0);
  v.bits[0] = 35;
  set_scale(&v, 1);
  err = s21_bank_round(v, &out);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(out.bits[0], 4);
  v.bits[0] = 25;
  set_scale(&v, 1);
  set_sign(&v, 1);
  err = s21_bank_round(v, &out);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(out.bits[0], 2);
  ck_assert_int_eq(get_sign(&out), 1);
}
END_TEST

START_TEST(test_conversions) {
  s21_decimal v;
  int err = s21_from_int_to_decimal(-123, &v);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(v.bits[0], 123);
  ck_assert_int_eq(get_sign(&v), 1);
  int out_int;
  err = s21_from_decimal_to_int(v, &out_int);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(out_int, -123);
  float out_float;
  err = s21_from_decimal_to_float(v, &out_float);
  ck_assert_int_eq(err, 0);
  ck_assert_float_eq_tol(out_float, -123.0f, 1e-6f);
}
END_TEST
static Suite *s21_decimal_suite(void) {
  Suite *s = suite_create("s21_decimal");
  TCase *tc_core = tcase_create("core");
  tcase_add_test(tc_core, test_get_set_sign);
  tcase_add_test(tc_core, test_get_set_scale);
  tcase_add_test(tc_core, test_clear_service_bits);
  tcase_add_test(tc_core, test_is_zero_and_decimal_zero);
  tcase_add_test(tc_core, test_get_set_bit);
  tcase_add_test(tc_core, test_shifts);
  tcase_add_test(tc_core, test_s21_compare_abs);
  tcase_add_test(tc_core, test_s21_mul_by_ten);
  tcase_add_test(tc_core, test_s21_normalize);
  tcase_add_test(tc_core, test_s21_bank_round);
  tcase_add_test(tc_core, test_conversions);
  suite_add_tcase(s, tc_core);
  return s;
}

int main(void) {
  Suite *s = s21_decimal_suite();
  SRunner *sr = srunner_create(s);
  srunner_run_all(sr, CK_VERBOSE);
  int number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? 0 : 1;
}