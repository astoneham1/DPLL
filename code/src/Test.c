#include <stdio.h>
#include <assert.h>
#include "Clause.h"
#include "ClauseSet.h"

/*
    Test the functions in the Clause ADT
*/
void test_Clause_ADT() {
    printf("Running Clause ADT tests...\n");

    // setup
    Clause c = new_Clause();
    assert(isEmptyClause(&c) == true);
    assert(numberOfLiterals(&c) == 0);

    // adding literals
    assert(addLiteral(&c, 5) == true);
    assert(addLiteral(&c, -3) == true);
    assert(numberOfLiterals(&c) == 2);
    assert(containsLiteral(&c, 5) == true);
    assert(containsLiteral(&c, 99) == false); 
    assert(isEmptyClause(&c) == false);
    assert(isUnitClause(&c) == false);

    // removing, with multiple of the same
    addLiteral(&c, 5); 
    assert(numberOfLiterals(&c) == 3);
    
    assert(removeLiteral(&c, 5) == true); // should remove both 5s
    assert(numberOfLiterals(&c) == 1);    // only -3 should be left
    assert(containsLiteral(&c, 5) == false);
    assert(isUnitClause(&c) == true);     // now a unit clause

    printf("Clause ADT tests passed\n");
}

/*
    Test the functions in the ClauseSet ADT
*/
void test_ClauseSet_ADT() {
    printf("Running ClauseSet ADT tests...\n");

    // setup
    ClauseSet cs = new_ClauseSet();
    assert(isEmptyClauseSet(&cs) == true);

    // build clauses
    Clause unit = new_Clause();
    addLiteral(&unit, 7);

    Clause empty = new_Clause();

    Clause normal = new_Clause();
    addLiteral(&normal, 1);
    addLiteral(&normal, -2);

    // adding and finding
    addClause(&cs, normal);
    addClause(&cs, unit);
    assert(numberOfClauses(&cs) == 2);
    assert(isEmptyClauseSet(&cs) == false);
    
    // findUnitClause
    assert(findUnitClause(&cs) == 1); 
    assert(containsEmptyClause(&cs) == false);

    // removing and empties
    addClause(&cs, empty);
    assert(numberOfClauses(&cs) == 3);
    assert(containsEmptyClause(&cs) == true);

    printf("ClauseSet ADT tests passed\n");
}

int main() {
    printf("Starting ADT tests\n");
    test_Clause_ADT();
    test_ClauseSet_ADT();
    printf("ADT tests complete\n");
}