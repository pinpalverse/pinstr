#ifndef __PIN_STR
#define __PIN_STR

char* string_append(const char*, const char*);  // Append to a string
char* string_strip(char*);                      // Strip whitespace left and right from a string
char* string_lstrip(char*);                     // Strip whitespace right from a string
char* string_rstrip(char*);                     // Strip whitespace left from a string
char* string_split(char*, char*, int);          // Split a string using a pattern, the integer is how
                                                // many times are in the array returned
int string_search(char*, char*);                // Search for a pattern inside a string, the return
                                                // value is index of its first occurence
int string_rsearch(char*, char*);               // Search for a pattern inside a string, the return
                                                // value is index of its last occurence

#endif
