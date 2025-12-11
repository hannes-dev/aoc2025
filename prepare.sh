#! /bin/sh

gcc -O9 -DPART=$2 $1.c $( [ "$1" = "2" ] && echo "-lm" ) -o $1_$2.out