/*
 * DPLLMain.c
 *
 * This file is for the main function
 */


#include "DPLL.h"
#include "DIMACS.h"
#include <stdlib.h>

/*
 * This is the main entry point to your program where you will set things up to call your DPLL function on a set of clauses in a DIMACS file.
 * Note: as mentioned in the handout, your main function should take the filename of the DIMACS file as the first command-line argument in argv below.
 */
int main(int argc, char *argv[]) {
    // CLA check
    if (argc != 2) {
        printf("Input Error\n");
        return 1;
    }

    // create parser object
    DIMACS parser = DIMACS_open(argv[1]);

    // input validation
    if (parser.stream == NULL) {
        printf("Input Error\n");
        return 1;
    }

    // more validation
    ClauseSet cs = new_ClauseSet();
    if (!DIMACS_readClauses(&parser, &cs)) {
        printf("Input Error\n");
        return 1;
    }

    // close parser
    DIMACS_close(&parser);

    // run through DPLL algorithm
    bool satisfiable = DPLL(&cs);

    // output to stdout
    if (satisfiable) {
        printf("true\n");
    } else {
        printf("false\n");
    }

    return 0;
}