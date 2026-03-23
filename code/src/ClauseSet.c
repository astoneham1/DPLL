/*
 * Source file for implementation of the ClauseSet declared in ClauseSet.h
 */

#include "ClauseSet.h"

/*
    Create a new clause set, with an empty array and a size of 0    
*/
ClauseSet new_ClauseSet() {
    ClauseSet cs = {0};
    cs.numClauses = 0;
    return cs;
}

/*
    Add a clause to the end of the array, ensure the current array size isn't too big, increment the counter
*/
bool addClause(ClauseSet* this, Clause clause) {
    if (this->numClauses >= MAX_CLAUSES) {
        return false;
    }

    this->clauses[this->numClauses] = clause;
    this->numClauses++;
    return true;
}

/*
    Remove the clause at the given index, replace it with the clause at the last index, decrement the counter
*/
bool removeClause(ClauseSet* this, int index) {
    if (index < 0 || index >= this->numClauses) {
        return false;
    }

    this->clauses[index] = this->clauses[this->numClauses-1];
    this->numClauses--;
    return true;
}

/*
    Return the clause at the provided index, validate the index first to ensure it is within bounds
*/
Clause* getClause(ClauseSet* this, int index) {
    if (index < 0 || index >= this->numClauses) {
        return NULL;
    }

    return &(this->clauses[index]);
}

/*
    Retrieve the number of clauses (size of the array)
*/
int numberOfClauses(ClauseSet* this) {
    return this->numClauses;
}

/*
    Check if the set is empty (size of the array is 0)
*/
bool isEmptyClauseSet(ClauseSet* this) {
    return this->numClauses == 0;
}

/*
    Loop through each clause and check if it is empty, if so return true, if not, return false.
*/
bool containsEmptyClause(ClauseSet* this) {
    for (int i = 0; i < this->numClauses; i++) {
        if (isEmptyClause(&(this->clauses[i]))) {
            return true;
        }
    }
    return false;
}

/*
    Loop through each clause and check if it is a unit clause, if so return the index, if not, return -1
*/
int findUnitClause(ClauseSet* this) {
        for (int i = 0; i < this->numClauses; i++) {
        if (isUnitClause(&(this->clauses[i]))) {
            return i;
        }
    }
    return -1;
}