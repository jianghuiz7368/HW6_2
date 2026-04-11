//Name: Jiang Hui Zheng
//ID: 116588223

#include "hw6.h"


//helper method to check if word matches the pattern
int matches(const char *word, const char *pattern, int wildcard_on) {

    if (!wildcard_on) return strcmp(word, pattern) == 0;
    

    int p_len = strlen(pattern);
    int word_len = strlen(word);

   
    if (pattern[p_len - 1] == '*') {
        int prefix_len = p_len - 1;
        if (word_len < prefix_len) return 0;
        return strncmp(word, pattern, prefix_len) == 0;
    } 
   
    else if (pattern[0] == '*') {
        int suffix_len = p_len - 1;
        if (word_len < suffix_len) return 0;
        return strcmp(word + (word_len - suffix_len), pattern + 1) == 0;
    }
    
    return strcmp(word, pattern) == 0;
}

int main(int argc, char *argv[]) {

    int s_found = 0;
    int r_found = 0; 
    int l_found = 0;
    int w_found = 0;
    char *search_text = NULL;
    char *replace_text = NULL;
    long start_line = 1;
    long end_line = -1;

   
    if (argc < 7) return MISSING_ARGUMENT;

    for (int i = 1; i < argc - 2; i++) {
        if (strcmp(argv[i], "-s") == 0) {
            if (s_found) return DUPLICATE_ARGUMENT;
            i++;
            if (i >= argc - 2 || argv[i][0] == '-') return S_ARGUMENT_MISSING;
            search_text = argv[i]; s_found = 1;
        } 

        else if (strcmp(argv[i], "-r") == 0) {
            if (r_found) return DUPLICATE_ARGUMENT;
            i++;
            if (i >= argc - 2 || argv[i][0] == '-') return R_ARGUMENT_MISSING;
            replace_text = argv[i]; r_found = 1;
        } 

        else if (strcmp(argv[i], "-l") == 0) {

            if (l_found) return DUPLICATE_ARGUMENT;
            i++;
            if (i >= argc - 2) return L_ARGUMENT_INVALID;
            char *arg_copy = strdup(argv[i]);
            char *first = strtok(arg_copy, ",");
            char *second = strtok(NULL, ",");

            if (!first || !second) { 
                free(arg_copy); 
                return L_ARGUMENT_INVALID; 
            }

            start_line = strtol(first, NULL, 10);
            end_line = strtol(second, NULL, 10);
            free(arg_copy);

            if (start_line <= 0 || (end_line != -1 && start_line > end_line)){ 
                return L_ARGUMENT_INVALID;
            }
            l_found = 1;
        } 

        else if (strcmp(argv[i], "-w") == 0) {
            if (w_found) return DUPLICATE_ARGUMENT;
            w_found = 1;
        }
    }

    

    FILE *infile = fopen(argv[argc - 2], "r");

    if (infile == NULL) {
        return INPUT_FILE_MISSING;}

    FILE *outfile = fopen(argv[argc - 1], "w");
    if (outfile == NULL) { 
        fclose(infile); 
        return OUTPUT_FILE_UNWRITABLE; 
    }

    if (!s_found) { 
        fclose(infile); fclose(outfile); 
        return S_ARGUMENT_MISSING; 
    }

    if (!r_found) { 
        fclose(infile); fclose(outfile); 
        return R_ARGUMENT_MISSING; 
    }

   
    if (w_found) {
        int len = strlen(search_text);
        int asterisk_count = 0;
        int asterisk_pos = -1;
        for (int i = 0; i < len; i++) {

            if (search_text[i] == '*') {
                asterisk_count++;
                asterisk_pos = i;
            }
        }

        if (asterisk_count != 1 || (asterisk_pos != 0 && asterisk_pos != len - 1)) {
            fclose(infile); fclose(outfile);
            return WILDCARD_INVALID;
        }
    }

    char line[MAX_LINE];
    int line_num = 1;
    while (fgets(line, sizeof(line), infile)) {
        int in_range = (line_num >= start_line && (end_line == -1 || line_num <= end_line));
        
        if (in_range && w_found) {
            for (int i = 0; line[i] != '\0'; ) {
                if (isalnum(line[i])) {
                    char word[MAX_LINE];
                    int len = 0;
                    while (line[i] != '\0' && isalnum(line[i])) {
                        word[len++] = line[i++];
                    }
                    word[len] = '\0';
                    if (matches(word, search_text, 1)) {
                        fputs(replace_text, outfile);
                    } else {
                        fputs(word, outfile);
                    }
                } else {
                    fputc(line[i++], outfile);
                }
            }
        } 
        else if (in_range) {
            char *cursor = line, *match;
            while ((match = strstr(cursor, search_text))) {
                fwrite(cursor, 1, match - cursor, outfile);
                fputs(replace_text, outfile);
                cursor = match + strlen(search_text);
            }
            fputs(cursor, outfile);
        } 
        else {
            fputs(line, outfile);
        }
        line_num++;
    }

    fclose(infile);
    fclose(outfile);
    return 0;
}