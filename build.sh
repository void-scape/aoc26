#!/bin/bash
COMPILE="cc -std=gnu99 -D_GNU_SOURCE -DNB_LINUX"
LINK="-g -lm -lX11"

mkdir -p build
$COMPILE aoc_d1.c -o build/aoc_d1 $LINK
$COMPILE aoc_d2.c -o build/aoc_d2 $LINK
