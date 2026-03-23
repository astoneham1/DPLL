/*
 * Source file for implementation of the Clause declared in Clause.h
 */

#include "Clause.h"

/*
    Create a new clause, with an empty array and a size of 0
*/
Clause new_Clause() {
    Clause c = {0};
    c.size = 0;
    return c;
}

/*
    Add a literal to the end of the array, ensure that the current array size isn't too big, increment the counter
*/
bool addLiteral(Clause* this, int literal) {
    if (this->size >= MAX_LITERALS) {
        return false;
    }

    this->literals[this->size] = literal;
    this->size++;
    return true;
}

/*
    Retrieve a literal from the array, ensure the index isn't out of bounds
*/
int getLiteral(Clause* this, int index) {
    if (index < 0 || index >= this->size) {
        return 0;
    }

   return this->literals[index];
}

/*
    Retrieve the number of literals (size of the array)
*/
int numberOfLiterals(Clause* this) {
    return this->size;
}

/*
    Loop through the array, once the item to remove is found, swap it with the last element, decrement the size of the array
*/
bool removeLiteral(Clause* this, int literal) {
    bool removed = false;
    int writeIndex = 0;

    for (int readIndex = 0; readIndex < this->size; readIndex++) {
        if (literal == this->literals[readIndex]) {
            removed = true;
        } else {
            this->literals[writeIndex] = this->literals[readIndex];
            writeIndex++;
        }
    }

    this->size = writeIndex;
    return removed;
}

/*
    Loop through the array and check if the literal exists
*/
bool containsLiteral(Clause* this, int literal) {
    for (int i = 0; i < this->size; i++) {
        if (this->literals[i] == literal) {
            return true;
        }
    }
    return false;
}

/*
    Check if the clause is empty
*/
bool isEmptyClause(Clause* this) {
    return this->size == 0;
}

/*
    Check if the clause is a unit clause (1 literal)
*/
bool isUnitClause(Clause* this) {
    return this->size == 1;
}