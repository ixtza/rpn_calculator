# Reverse Polish Notation Calculator

The program accepts input of simple math formated **Reverse Polish Notation** formula and calculate it accordingly.

## Feature

 - Variable assignment (non cross referencing)
 - Trigonometry function (excluding inverse & does not support cross referencing from variable)

## Getting Started

### Using Make build

```
make build && ./program
```

### Using GCC

```
gcc calculator.h fnc.c hash.c rdp.c main.c -o program && ./program
```

## Example

### 1. With Assignment and Trigonometry

input:
```
a=30
a sin(30) +
```
output:
```
Value: 29.011968
```

## Data Strucuture

### Variable Assignment

Using sscanf and its type conversion for specifying its allowed set, the program would then detect wether the input is a declaration or a trigonometry function invokation.

In the case of declaration the data structure utilize simple hashing algorithm, by K&R 2nd. edition. TLDR. the hash value is obtained by iterating each of letter from the variable name and multiplying its sum with certain number. The number 31, although specific, have a variety assumption regarding its background of use from cheap RISC cost to collision prevention/spreads.

## Bibliography

- Brian W. Kernighan and Dennis M. Ritchie. 1988. The  C Programming Language (2nd. ed.). Prentice Hall Professional Technical Reference. (Chapter 7)