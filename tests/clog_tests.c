//
// Created by everythingnice on 8/26/24.
//

#ifdef NDEBUG
#undef NDEBUG
#endif

#include "CUnit/CUnitCI.h"
#include "clog.h"
#include <unistd.h>

#define MESSAGE "MESSAGE"

static void test_level(int level) {
    const int buf_sz = 1024;
    char buf[buf_sz];
    memset(buf, 0, buf_sz);

    FILE *old_stderr = stderr;
    FILE *new_stderr = tmpfile();

    stderr = new_stderr;

    // Must be right before the call to clog to calculate what the correct line number will be
    int lineno = __LINE__ + 1;
    clog(level, MESSAGE);
    stderr = old_stderr;
    rewind(new_stderr);

    while (NULL != fgets(buf, buf_sz, new_stderr)) {
    }

    char linestr[10];
    sprintf(linestr, "%d", lineno);

    CU_ASSERT_PTR_NOT_NULL(strstr(buf, __FILENAME__))
    CU_ASSERT_PTR_NOT_NULL(strstr(buf, linestr))
    CU_ASSERT_PTR_NOT_NULL(strstr(buf, MESSAGE))

    fclose(new_stderr);
}

static void test_debug(void) {
    test_level(DBG);
}

static void test_trace(void) {
    test_level(TRACE);
}

static void test_info(void) {
    test_level(INFO);
}

static void test_warn(void) {
    test_level(WARN);
}

static void test_emerg(void) {
    test_level(EMERG);
}

CUNIT_CI_RUN("Suite: Logging Tests",
             CUNIT_CI_TEST(test_debug),
             CUNIT_CI_TEST(test_trace),
             CUNIT_CI_TEST(test_info),
             CUNIT_CI_TEST(test_warn),
             CUNIT_CI_TEST(test_emerg));