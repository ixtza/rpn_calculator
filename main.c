/**
 * NOTE:
 *
 * - In c it seems they put a safe net on every string operation,
 * where if it returns null, that means that it is out of memory.
 */

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "calculator.h"

int main() {
  run_rpn();
  return 0;
}