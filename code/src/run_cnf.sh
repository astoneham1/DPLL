#!/bin/bash

if [ ! -x "./DPLLMain" ]; then
    echo "Error: ./DPLLMain not found or not executable"
    exit 1
fi

echo "Running .cnf tests..."
echo "========================================"

for file in *.cnf; do
    if [ -f "$file" ]; then
        echo "Testing: $file"
        ./DPLLMain "$file"
        echo "----------------------------------------"
    fi
done

echo "All tests complete"