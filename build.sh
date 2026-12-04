#!/bin/bash
COMPILE="cc -std=gnu99 -D_GNU_SOURCE -DNB_LINUX -Wall -Wno-unused-function"
LINK="-g -lm -lX11"

mkdir -p build
$COMPILE aoc_d1.c -o build/aoc_d1 $LINK &
$COMPILE aoc_d2.c -o build/aoc_d2 $LINK &
$COMPILE aoc_d3.c -o build/aoc_d3 $LINK
