#include <stdio.h>
#include <string.h>
#include <math.h>

#include "calculator.h"

int fnc_math(rpn_stack* rpn_s, char* fnc) {
  double tmp;
  if (!strcmp("sin", fnc)) {
    if (!rpn_isempty(rpn_s)) {
      rpn_push(rpn_s, sin(rpn_pop(rpn_s)));
      return 1;
    }
  } else if (!strcmp("cos", fnc)) {
    if (!rpn_isempty(rpn_s)) {
      rpn_push(rpn_s, cos(rpn_pop(rpn_s)));
      return 1;
    }
  } else if (!strcmp("tan", fnc)) {
    if (!rpn_isempty(rpn_s)) {
      rpn_push(rpn_s, tan(rpn_pop(rpn_s)));
      return 1;
    }
  } else if (!strcmp("print", fnc)) {
    if (!rpn_isempty(rpn_s)) {
      tmp = rpn_head(rpn_s);
      printf("%f\n", tmp);
      return 1;
    }
  }
  return 0;
};