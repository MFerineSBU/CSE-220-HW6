//Matthew Ferine ID: 116961912
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <getopt.h>
#include "hw6.h"

int is_wildcard(const char *words){
    if(words == NULL || *words == '\0' ){ //If there's no string input it's invalid return -1
        return -1;
    }
    int length = strlen(words);
    int contains_ast=0; 
    for(int i = 0; i<length; i++){
        if(words[i]=='*'){
            contains_ast++;  //loop through the length of words and if we find a *, increment the counter
        }
    }
    if(contains_ast == 0){
        return 0;  //If no asterisks, return 0, valid but not a wildcard
    }
    if(contains_ast > 1){
        return -2; //If there's more than 1 *, invalid wildcard, must be 1
    }
    if(words[0] == '*' && words[length - 1] == '*'){
        return -2;  //Explicitly ensure that both asterisks are not present
    }
    if(words[0] != '*' && words[length-1] != '*'){
        return -2; //Explicitly ensure that the * are in the right places
    }
    return contains_ast; //If all checks pass, return the amount of asterisks
}

int check_if_missing_arg(int argc){
    if(argc < 7){ //if there's fewer than 7 command line arguments, return missing argument
        return MISSING_ARGUMENT; 
    }
    else{
        return 0;  //Otherwise, return 0
    }
}


int check_for_input_and_output_file(int argc, char *argv[]){
    char *infile = argv[argc-2];
    char *outfile = argv[argc-1];  //Define the input and output files 
    FILE *input_file = fopen(infile, "r"); //Open both files to make sure they're there
    FILE *output_file = fopen(outfile, "w");
    if (input_file == NULL)
    {
        return INPUT_FILE_MISSING;
    }
    else if(output_file == NULL){   
        fclose(input_file);
        return OUTPUT_FILE_UNWRITABLE;
    } //If either are open, return the respective error 
    else{
        fclose(input_file);
        fclose(output_file); //Otherwise, close both files and return 0 
        return 0; 
    }
}

int read_l(char *arg, long *start_line, long *end_line){
    if(arg == NULL || arg[0] == '-'){
        return L_ARGUMENT_INVALID;  //If no string or if it begins with a -, return invalid
    }
    char buf [strlen(arg) + 1]; //make a buffer to store string in 
    strcpy(buf, arg); //copy string to buffer

    char *comma = strchr(buf, ',');
    if (comma == NULL){
        return L_ARGUMENT_INVALID; //If no comma, invalid
    }
    *comma = '\0'; 
    char *start_str = buf; 
    char *end_str = comma + 1; 
    char *result_ptr_s, *result_ptr_e; //Set up strings and pointers to use for strtol 
    
    *start_line = strtol(start_str, &result_ptr_s, 10);
    *end_line = strtol(end_str, &result_ptr_e, 10); //convert start and end to long
    if(*start_line == 0 || *end_line == 0){
        return L_ARGUMENT_INVALID; //If either are 0, return invalid
    }
    if(*start_line > *end_line){ //If the starting line is greater than the end, return invalid
        return L_ARGUMENT_INVALID; 
    }
    return 0;  //If valid, return 0
}


void replace_words(const char *position, const char *search, const char *replace, FILE *out_file){
    const char *pos = position;  //Set position 
    size_t s_length = strlen(search);
    size_t r_length = strlen(replace); //define lengths of search and replacement texts

    while(1){ //While this is true
        const char *checks = strstr(pos, search); //Finds instances of the search text 
        if(checks == NULL){ //If there's no more instance of the search text
            fputs(pos, out_file); //write the string into the file and break
            break;
        }
        fwrite(pos, 1, checks - pos, out_file); //Write before checks
        fwrite(replace, 1, r_length, out_file); //Write the replacements

        pos = checks + s_length; //Move the position along 
    }
    
}
int is_word(char a){
    return (a == '_' || isdigit((unsigned char)a) || isalpha((unsigned char)a));    //Check that the passed character is a letter, number, or underscore
}
int is_space_or_punc(char a){
    return (a == '\0' || isspace((unsigned char)a) || ispunct((unsigned char)a)); //Check that the passed character is a character such as the end of the string, whitespace, or a punctuation mark
}
void split_wildcard(const char *words, char *pre, char *suf){
    const char *ast = strchr(words, '*'); //Find the first instance of *
    if(ast == words){ 
        pre[0] = '\0'; //If we find that the words start with *, we match with the suffix meaning the prefix is empty
        strcpy(suf, words + 1); //we copy this into the suffix 
    } else{
        strcpy(pre, words);  //We do the exact opposite if the asterisk does not come first 
        pre[ast-words] = '\0';  //set null terminator right after * 
        suf[0] = '\0'; //Suffix is empty
    }
}
int wildcard_match(const char *line, const char *pos, const char *pre, const char *suf){
    const char *begin = pos; //beginning marker
    if(begin > line && !is_space_or_punc(begin[-1])){ //If the word doesn't begin at a whitespace, punctuation mark, or \0 or it isn't at the beginning of the line, exit
        return -1; 
    }
    const char *last = begin; 
    while(is_word(*last)){
        last++;  //Retrieve the marker of the end
    }
    if(!is_space_or_punc(*last)){
        return -1; //If the word doesn't end at a whitespace, punctuation mark, or \0, exit
    }
    size_t word_len = last - begin; 
    size_t pre_len = strlen(pre); 
    size_t suf_len = strlen(suf); //Set up length variables for word, prefix, and suffix

    if(pre_len > 0){ //If we are doing a prefix wildcard
        if(word_len < pre_len){
            return -1; //Exit if prefix is longer than word
        }
        if(strncmp(begin, pre, pre_len) != 0){ 
            return 0; //If we don't find the prefix, return 0
        }
        return last - pos;  //Return length of matched word
    }
    if(suf_len > 0){ //If we are doing a suffix wild card
        if(word_len < suf_len){
            return 0;  //Exit if suffix is longer than word 
        }
        if(strncmp(last - suf_len, suf, suf_len) != 0){//If we don't find the suffix, return 0
            return 0;
        }
        return last - pos;  //Return length of matched word
    }
    return 0; 
}
void wildcard_replace(const char *line, const char *pre, const char *suf, const char *replace, FILE *output){
    const char *pos = line; //Start current position at the specific line

    while(*pos && *pos != '\n'){ //Go through the line
        int match_length = wildcard_match(line, pos, pre, suf); //Find how long the matching word is 
        if(match_length > 0){ //If we've found a matching word
            fputs(replace, output); //Apply replacement text
            pos += match_length;  //Increment the position
        } else{ 
            fputc(*pos, output); //Otherwise copy as is and move on
            pos++; 
        }
    }
    if (*pos == '\n') {
        fputc('\n', output); //Add on the newline
    }
    
}
int search_and_replace(char *input_file, char *output_file,  char *search,  char *replace, long start, long end){
    char buf[MAX_LINE+2]; //Buffer for reading each line
    FILE *input = fopen(input_file, "r");
    if(!input){
        return INPUT_FILE_MISSING;  //If opening fails for whatever reason
    }
    FILE *output = fopen(output_file, "w"); 
    if(!output){
        return OUTPUT_FILE_UNWRITABLE;  //If making output file fails for whatever reason
    }

    int wildcard_marked = (is_wildcard(search)==1); //Test if we are doing a wildcard search
    char pre[MAX_SEARCH_LEN + 1];
    char suf[MAX_SEARCH_LEN + 1];
    if(wildcard_marked){
        split_wildcard(search, pre, suf); //If we are doing a wildcard, call split func
    }
    long line_pos = 1; //Line position
    while(fgets(buf, sizeof(buf), input)){ //Read input file line by line
        if(line_pos >= start && line_pos <= end ){
            if(wildcard_marked){
                wildcard_replace(buf, pre, suf, replace, output); //If we're doing a wildcard search, call wildcard replace instead of normal replace
            } else{
                replace_words(buf, search, replace, output); //If the line is within range, do the replacement
            }
        } else {
            fputs(buf, output); //If not, write the line like normal 
        }
        line_pos++; //Move to next line
    }
    fclose(input);
    fclose(output);
    return 0; 
}

int main(int argc, char *argv[]) {
    int v, option;
    int find_s = 0, find_r = 0, find_l = 0, find_w = 0;
    long start_line = 1, end_line = MAX_LINE;  
    char *search = NULL,  *replace = NULL;
    char *infile = argv[argc-2]; 
    char *outfile= argv[argc-1];  //Establish needed variables
    
    
    v = check_if_missing_arg(argc);
    if(v) return v;

    while((option = getopt(argc, argv, "s:r:l:w")) != -1){ //Use getopt to check for duplicates
        switch (option)
        {
        case 's':
            if (find_s++){
                return DUPLICATE_ARGUMENT;
            } 
            if (optarg == NULL || optarg[0] == '-'){
                return S_ARGUMENT_MISSING; //Error cases for s option
            } 
            search = optarg;
            break;
        case 'r':
            if (find_r++){
                return DUPLICATE_ARGUMENT; //Error cases for r option
            } 
            if (optarg == NULL || optarg[0] == '-'){
                return R_ARGUMENT_MISSING;
            } 
            replace = optarg;
            break;
        case 'l':                           //Error cases for l option
            if (find_l++){
                return DUPLICATE_ARGUMENT;
            } 
            if (optarg[0] == '-'){
                return L_ARGUMENT_INVALID;
            } 
            if(read_l(optarg, &start_line, &end_line)){
                return L_ARGUMENT_INVALID; 
            }
            break;
        case 'w': //W error case
            if (find_w++){
                return DUPLICATE_ARGUMENT;
            }
            break;
        default:
            break;
        }
    }


    v = check_for_input_and_output_file(argc, argv); //Check for input and output files
    if(v) return v; 
    if(!find_s){
        return S_ARGUMENT_MISSING; //If we didn't find s, return it's missing
    }
    if(!find_r){
        return R_ARGUMENT_MISSING; //If we didn't find r, return that it's missing
    }
    if (find_w) {
        int w = is_wildcard(search); //Check for valid wildcard
        if (w <= 0) return WILDCARD_INVALID;
    }
    v = search_and_replace(infile, outfile, search, replace, start_line, end_line); //Conduct search
    return v;
}
