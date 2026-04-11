//Matthew Ferine ID: 116961912
#include "unit_tests.h"
#include "hw6.h"
static char args[ARGS_TEXT_LEN];

Test(err_tests, test_case_err1) {
    char *test_name = "test_case_err1";
    sprintf(args, "");
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, MISSING_ARGUMENT);
}
Test(err_tests, test_case_err2) {
    char *test_name = "test_case_err2";
    prep_files("err.txt", test_name);
    sprintf(args, "-s hello -s hi -r world %s/%s.in.txt %s/%s.out.txt", TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, DUPLICATE_ARGUMENT);
}
Test(err_tests, test_case_err3) {
    char *test_name = "test_case_err3";
    sprintf(args, "-s hello -r world no_such_file.txt out.txt");
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, INPUT_FILE_MISSING);
}
Test(err_tests, test_case_err4) {
    char *test_name = "test_case_err4";
    prep_files("err.txt", test_name);
    sprintf(args, "-s hello -r world %s/%s.in.txt /",TEST_INPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, OUTPUT_FILE_UNWRITABLE);
}
Test(err_tests, test_case_err5) {
    char *test_name = "test_case_err5";
    prep_files("err.txt", test_name);
    sprintf(args, "-l 1,20 -w hello %s/%s.in.txt %s/%s.out.txt", TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, S_ARGUMENT_MISSING);
}
Test(err_tests, test_case_err6) {
    char *test_name = "test_case_err6";
    prep_files("err.txt", test_name);
    sprintf(args,"-l 1,20 -s hello %s/%s.in.txt %s/%s.out.txt", TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, R_ARGUMENT_MISSING);
}
Test(err_tests, test_case_err7) {
    char *test_name = "test_case_err7";
    prep_files("err.txt", test_name);
    sprintf(args, "-s hello -r world -l 10,-5 %s/%s.in.txt %s/%s.out.txt", TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, L_ARGUMENT_INVALID);
}
Test(err_tests, test_case_err8) {
    char *test_name = "test_case_err8";
    prep_files("err.txt", test_name);
    sprintf(args, "-s he*llo -r world -w %s/%s.in.txt %s/%s.out.txt", TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, WILDCARD_INVALID);
}
Test(err_tests, test_case_noerr) {
    char *test_name = "stu_success";
    prep_files("err.txt", test_name);
    sprintf(args, "-s hello -r the %s/%s.in.txt %s/%s.out.txt", TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}
Test(standard_tests, test_case_1){
    char *test_name = "test_case_1";
    prep_files("testsimple.txt", test_name);
    sprintf(args, "-s Jock -r JOCK %s/%s.in.txt %s/%s.out.txt", TEST_INPUT_DIR, test_name,TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}
Test(standard_tests, test_case_2) {
    char *test_name = "test_case_2";
    prep_files("testsimple.txt", test_name);
    sprintf(args, "-s xyznotfound -r REPLACED %s/%s.in.txt %s/%s.out.txt",TEST_INPUT_DIR, test_name,TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}
Test(standard_tests, test_case_3) {
    char *test_name = "test_case_3";
    prep_files("testsimple.txt", test_name);
    sprintf(args, "-s e -r E %s/%s.in.txt %s/%s.out.txt", TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}
Test(standard_tests, test_case_4) {
    char *test_name = "test_case_4";
    prep_files("testsimple.txt", test_name);
    sprintf(args, "-s Mr. -r MR. -l 1,4 %s/%s.in.txt %s/%s.out.txt", TEST_INPUT_DIR, test_name,TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}

Test(standard_tests, test_case_5) {
    char *test_name = "test_case_5";
    prep_files("testsimple.txt", test_name);
    sprintf(args, "-s Mr. -r MR -l 5,7 %s/%s.in.txt %s/%s.out.txt", TEST_INPUT_DIR, test_name,TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}
Test(wild_tests, wild_1) {
    char *test_name = "wild_1";
    prep_files("wildtests.txt", test_name);
    sprintf(args, "-s Jud* -r JUD -w %s/%s.in.txt %s/%s.out.txt",TEST_INPUT_DIR, test_name,TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}
Test(wild_tests, wild_2) {
    char *test_name = "wild_2";
    prep_files("wildtests.txt", test_name);
    sprintf(args, "-s *fax -r See -w %s/%s.in.txt %s/%s.out.txt",TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}
Test(wild_tests, wild_3) {
    char *test_name = "wild_3";
    prep_files("wildtests.txt", test_name);
    sprintf(args, "-s a* -r dr -w %s/%s.in.txt %s/%s.out.txt",TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}
Test(wild_tests, wild_4) {
    char *test_name = "wild_4";
    prep_files("wildtests.txt", test_name);
    sprintf(args, "-s Wh* -r th -l 2,3 -w %s/%s.in.txt %s/%s.out.txt",TEST_INPUT_DIR, test_name,TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}
Test(wild_tests, wild_5) {
    char *test_name = "wild_5";
    prep_files("wildtests.txt", test_name);
    sprintf(args, "-s xyz* -r REPLACED -w %s/%s.in.txt %s/%s.out.txt",TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}
