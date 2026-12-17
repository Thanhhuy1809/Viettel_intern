#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

void test_begin(const char *title);

void test_check(const char *name, int passed);

int test_summary(void);

#endif
