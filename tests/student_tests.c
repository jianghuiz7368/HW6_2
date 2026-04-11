//Name: Jiang Hui Zheng
//ID: 116588223


#include "hw6.h"
#include "unit_tests.h"

TestSuite(student_tests, .timeout=TEST_TIMEOUT);
static char args[ARGS_TEXT_LEN];
// MISSING_ARGUMENT: fewer than 7 args
Test(student_tests, missing_argument, .description="Fewer than 7 args returns MISSING_ARGUMENT") {
    char *test_name = "missing_argument";
    sprintf(args, "-s hello -r y tests.in.orig/unix.txt");
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, MISSING_ARGUMENT);
}
Test(student_tests, s_no_value_given, .description="-s flag provided but value is missing before input file") {
    char *test_name = "s_no_value_given";
    prep_files("turing.txt", test_name);
    sprintf(args, "-r bye -l 2,9 -s %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, S_ARGUMENT_MISSING);
}
// DUPLICATE_ARGUMENT: -s appears twice
Test(student_tests, duplicate_argument_s, .description="-s appears twice returns DUPLICATE_ARGUMENT") {
    char *test_name = "duplicate_argument_s";
    prep_files("unix.txt", test_name);
    sprintf(args, "-s te -s gre -r noo -l 1,5 %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, DUPLICATE_ARGUMENT);
}

// DUPLICATE_ARGUMENT: -r appears twice
Test(student_tests, duplicate_argument_r, .description="-s appears twice returns DUPLICATE_ARGUMENT") {
    char *test_name = "duplicate_argument_s";
    prep_files("unix.txt", test_name);
    sprintf(args, "-s ger -r ree -s see -l 1,5 %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, DUPLICATE_ARGUMENT);
}

// INPUT_FILE_MISSING: input file does not exist
Test(student_tests, input_file_missing, .description="Missing input file returns INPUT_FILE_MISSING") {
    char *test_name = "input_file_missing";
    sprintf(args, "-s bo -r er -l 1,5 tests.in/nonexistent.txt %s/%s.out.txt",
            TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, INPUT_FILE_MISSING);
}

// OUTPUT_FILE_UNWRITABLE: output directory does not exist
Test(student_tests, output_file_unwritable, .description="Unwritable output returns OUTPUT_FILE_UNWRITABLE") {
    char *test_name = "output_file_unwritable";
    prep_files("unix.txt", test_name);
    sprintf(args, "-s ee -r ay -l 1,5 %s/%s.in.txt /root/output.txt",
            TEST_INPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, OUTPUT_FILE_UNWRITABLE);
}

// S_ARGUMENT_MISSING: -s flag not provided
Test(student_tests, s_argument_missing, .description="Missing -s returns S_ARGUMENT_MISSING") {
    char *test_name = "s_argument_missing";
    prep_files("unix.txt", test_name);
    sprintf(args, "-r yoo -l 1,5 %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, S_ARGUMENT_MISSING);
}

// R_ARGUMENT_MISSING: -r flag not provided
Test(student_tests, r_argument_missing, .description="Missing -r returns R_ARGUMENT_MISSING") {
    char *test_name = "r_argument_missing";
    prep_files("unix.txt", test_name);
    sprintf(args, "-s test -l 1,5 %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, R_ARGUMENT_MISSING);
}

// L_ARGUMENT_INVALID: start > end
Test(student_tests, l_argument_invalid, .description="start_line > end_line returns L_ARGUMENT_INVALID") {
    char *test_name = "l_argument_invalid";
    prep_files("unix.txt", test_name);
    sprintf(args, "-s test -r yes -l 10,5 %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, L_ARGUMENT_INVALID);
}

// WILDCARD_INVALID: * in the middle of search text
Test(student_tests, wildcard_invalid, .description="Wildcard * in middle returns WILDCARD_INVALID") {
    char *test_name = "wildcard_invalid";
    prep_files("unix.txt", test_name);
    sprintf(args, "-s hel*lo -r c -w -l 1,5 %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, WILDCARD_INVALID);
}

// PRIORITY TEST: input file missing AND -s missing -> INPUT_FILE_MISSING wins
Test(student_tests, priority_input_over_s, .description="INPUT_FILE_MISSING has higher priority than S_ARGUMENT_MISSING") {
    char *test_name = "priority_input_over_s";
    sprintf(args, "-r as -l 1,5 tests.in/nonexistent.txt %s/%s.out.txt",
            TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_error_exit(status, INPUT_FILE_MISSING);
}

// SUCCESSFUL RUN: valid args, normal exit
Test(student_tests, successful_run, .description="Valid args returns 0") {
    char *test_name = "successful_run";
    prep_files("unix.txt", test_name);
    sprintf(args, "-s a -r A -l 1,5 %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    int status = run_using_system_no_valgrind(test_name, args);
    expect_normal_exit(status);
}


 //* PART 2: Simple search and replace


// Replace all occurrences on the same line
Test(student_tests, replace_multiple_same_line, .description="Replace all occurrences of search text on same line") {
    char *test_name = "replace_multiple_same_line";
    prep_files("unix.txt", test_name);
    sprintf(args, "-s t -r T %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    run_using_system_no_valgrind(test_name, args);
    expect_outfile_matches(test_name);
}

// Replace text that appears inside another word 
Test(student_tests, replace_substring, .description="Replace search text that appears inside a larger word") {
    char *test_name = "replace_substring";
    prep_files("unix.txt", test_name);
    sprintf(args, "-s Hello -r X %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    run_using_system_no_valgrind(test_name, args);
    expect_outfile_matches(test_name);
}

// Replace only within -l range, lines outside unchanged
Test(student_tests, replace_within_range, .description="Replace only within line range, outside lines unchanged") {
    char *test_name = "replace_within_range";
    prep_files("turing.txt", test_name);
    sprintf(args, "-s the -r THE -l 5,10 %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    run_using_system_no_valgrind(test_name, args);
    expect_outfile_matches(test_name);
}


 //* PART 3: Wildcard search and replace

//replace words starting with "tri"
Test(student_tests, wildcard_prefix, .description="Prefix wildcard tri* replaces words starting with tri") {
    char *test_name = "wildcard_prefix";
    prep_files("unix.txt", test_name);
    sprintf(args, "-s tri* -r angle -w %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    run_using_system_no_valgrind(test_name, args);
    expect_outfile_matches(test_name);
}

//replace words ending with "ed"
Test(student_tests, wildcard_suffix, .description="Suffix wildcard *ed replaces words ending with ed") {
    char *test_name = "wildcard_suffix";
    prep_files("unix.txt", test_name);
    sprintf(args, "-s *ed -r look -w %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    run_using_system_no_valgrind(test_name, args);
    expect_outfile_matches(test_name);
}

// punctuation boundaries
Test(student_tests, wildcard_punctuation_boundary, .description="Wildcard matches word surrounded by punctuation") {
    char *test_name = "wildcard_punctuation_boundary";
    prep_files("punctuation.txt", test_name);
    sprintf(args, "-s th* -r WOLFIE -w %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    run_using_system_no_valgrind(test_name, args);
    expect_outfile_matches(test_name);
}

// Word that does nnot match wildcard is left unchanged
Test(student_tests, wildcard_no_match, .description="Words not matching wildcard are left unchanged") {
    char *test_name = "wildcard_no_match";
    prep_files("oneword.txt", test_name);
    sprintf(args, "-s xyz* -r WOLFIE -w %s/%s.in.txt %s/%s.out.txt",
            TEST_INPUT_DIR, test_name, TEST_OUTPUT_DIR, test_name);
    run_using_system_no_valgrind(test_name, args);
    expect_outfile_matches(test_name);
}