//Matthew Ferine ID: 116961912

All of my test cases are meant to cover various possible cases that could occur when conducting
either a normal search or a wildcard search. I will briefly go over what each test suite covers. 

err_tests: 
test_case_err1: MISSING_ARGUMENT  
test_case_err2: DUPLICATED_ARGUMENTS 
test_case_err3: INPUT_FILE_MISSING 
test_case_err4: OUTPUT_FILE_UNWRITABLE  
test_case_err5: S_ARGUMENT_MISSING 
test_case_err6: test_case_err1: R_ARGUMENT_MISSING 
test_case_err7: L_ARGUMENT_INVALID 
test_case_err8: WILDCARD_INVALID 
The last test case here tests that it succeeds without error. 

The next test suite tests standard tests for the normal search 
The first test is a standard replacement 
The second test tests what happens if there's no match 
The third test tests when there's multiple matches on the same line
The fourth test makes sure line range works
The fifth test tests a different set of lines

The next test suite tests wildcard searches 
The first test is a prefix wildcard 
The second test is a suffix wildcard 
The third test is a test to make sure that it only does prefixes and not when the letter is found in the word.
The fourth test tests the line range 
The fifth test tests when there is no wildcard match 