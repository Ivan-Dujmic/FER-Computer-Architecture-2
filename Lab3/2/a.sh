#!/bin/bash

BASE="/sys/devices/system/cpu"

# Header
printf "%-6s" "CPU"
for idx in {0..3}; do
    printf "| %-25s" "index$idx (C/L/A)"
done
echo
printf "%-6s" "------"
for idx in {0..3}; do
    printf "+--------------------------"
done
echo

# Rows
for cpu in {0..11}; do
    printf "%-6s" "CPU$cpu"

    for idx in {0..3}; do
        CACHE_DIR="$BASE/cpu${cpu}/cache/index${idx}"

        if [ -d "$CACHE_DIR" ]; then
            size=$(cat "$CACHE_DIR/size" 2>/dev/null)
            line=$(cat "$CACHE_DIR/coherency_line_size" 2>/dev/null)
            ways=$(cat "$CACHE_DIR/ways_of_associativity" 2>/dev/null)
            printf "| %-25s" "${size}/${line}/${ways}"
        else
            printf "| %-25s" "N/A"
        fi
    done
    echo
done
