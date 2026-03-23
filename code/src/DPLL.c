/*
 * DPLL.c
 * This is the source file where you will implement DPLL
 *
 *
 */


#include <stdio.h>
#include "DPLL.h"

/*
 * Below here is where you can put any static (akin to "private") helper functions not listed in the module interface
 */

 /*
    Helper function to simplify a clause set
 */
void simplify(ClauseSet* cs, int literal) {
    int i = 0;
    while (i < numberOfClauses(cs)) {
        Clause* c = getClause(cs, i);
        if (containsLiteral(c, literal)) {
            removeClause(cs, i);
        } else {
            removeLiteral(c, -literal);
            i++;
        }
    }
}

/*
 * This is where you must implement all non-static (akin to "public") functions listed in the module interface
 */

/*
    Main recursive DPLL algorithm
*/ 
bool DPLL(ClauseSet* this) {
    // base cases
    if (isEmptyClauseSet(this)) {
        return true;
    }

    if (containsEmptyClause(this)) {
        return false;
    }

    // unit clauses
    int unitIndex = findUnitClause(this);
    if (unitIndex != -1) {
        Clause* unitClause = getClause(this, unitIndex);
        int literal = getLiteral(unitClause, 0);
        simplify(this, literal);
        return DPLL(this);
    }

    // guessing
    Clause* firstClause = getClause(this, 0);
    int guess = getLiteral(firstClause, 0);

    ClauseSet copy1 = *this;
    simplify(&copy1, guess);
    if (DPLL(&copy1)) {
        return true;
    }

    // wrong guess
    ClauseSet copy2 = *this;
    simplify(&copy2, -guess);
    return DPLL(&copy2);
}