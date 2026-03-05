/*
 * This app tests scanu()                
 */
#include "user_lib.h"
#include "string.h"
#include "util/types.h"

int main(int argc, char *argv[]){
    char str1[128], str2[128];
    printu("=== Test Begins ===\n");
    printu(">>> $");
    scanu("%s %s", str1, str2);
    printu("\n%s %s\n", str1, str2);
    printu("\n=== Test Ends ===\n");
    exit(0);
    return 0;
}