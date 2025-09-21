#!/bin/bash

# Script to check and report norminette errors in all C files
# Usage: ./fix_norminette.sh

echo "🧼 Checking norminette compliance for all C files..."
echo "=================================================="

# Find all .c and .h files
C_FILES=$(find src includes -name "*.c" -o -name "*.h" 2>/dev/null)
TOTAL_FILES=0
OK_FILES=0
ERROR_FILES=0

if [ -z "$C_FILES" ]; then
    echo "❌ No C files found in src/ or includes/ directories"
    exit 1
fi

# Check each file
for file in $C_FILES; do
    TOTAL_FILES=$((TOTAL_FILES + 1))
    echo -n "Checking $file... "
    
    # Run norminette on the file
    RESULT=$(python3 -m norminette "$file" 2>&1)
    
    if echo "$RESULT" | grep -q "OK!"; then
        echo "✅ OK"
        OK_FILES=$((OK_FILES + 1))
    else
        echo "❌ ERRORS"
        ERROR_FILES=$((ERROR_FILES + 1))
        echo "$RESULT" | grep "Error:" | head -5  # Show first 5 errors
        if [ $(echo "$RESULT" | grep -c "Error:") -gt 5 ]; then
            echo "    ... and more errors"
        fi
        echo ""
    fi
done

echo "=================================================="
echo "📊 SUMMARY:"
echo "Total files checked: $TOTAL_FILES"
echo "Files passing norminette: $OK_FILES"
echo "Files with errors: $ERROR_FILES"

if [ $ERROR_FILES -eq 0 ]; then
    echo "🎉 All files pass norminette!"
    exit 0
else
    echo "⚠️  $ERROR_FILES files need fixing"
    echo ""
    echo "💡 Common fixes needed:"
    echo "  - Replace spaces with tabs for indentation"
    echo "  - Split functions longer than 25 lines"
    echo "  - Move variable declarations to function start"
    echo "  - Remove extra empty lines in functions"
    echo "  - Fix lines longer than 80 characters"
    exit 1
fi
