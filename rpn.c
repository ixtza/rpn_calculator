#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "calculator.h"

rpn_stack* rpn_new() {
  rpn_stack* rpn_s = (rpn_stack*)malloc(sizeof(rpn_stack));
  rpn_s->pos = 0;
  return rpn_s;
}

int rpn_isempty(rpn_stack* rpn_s) {
  if (rpn_s->pos > 0) return FALSE;
  printf("Stack is empty\n");
  return TRUE;
}

int rpn_push(rpn_stack* rpn_s, double val) {
  if (rpn_s->pos < MAXSIZE) {
    rpn_s->stack[rpn_s->pos++] = val;
    return 1;
  }
  return 0;
};

double rpn_head(rpn_stack* rpn_s) {
  if (rpn_s->pos > 0)
    return rpn_s->stack[rpn_s->pos - 1];
  return 0;
}

double rpn_pop(rpn_stack* rpn_s) {
  if (rpn_s->pos > 0)
    return rpn_s->stack[(rpn_s->pos = --(rpn_s->pos))];
  return 0;
};

void run_rpn() {
  char input[MAXSIZE];
  char op;
  char decl[64];
  char fnc[50];
  char sval[50];
  double val;
  double temp;

  mymap* mp = mymap_new();
  mymap* mpp;
  mymap** hashtab = hashtab_new();
  rpn_stack* rpn_s = rpn_new();

  printf("Value: %lf\n", rpn_head(rpn_s));
  while (scanf("%s", input) > 0) {
    op = getop(input);
    switch (op) {
      case NAME:
        // check if its a math ops
        if (sscanf(input, "%[^()0-9-.](%lf)", decl, &val) == 2) {
          /* math function */
          sscanf(input, "%*[^(](%[^)]s)", sval);
          if (getop_numeric(sval) == INVALID) {
            // error
            printf("Invalid input at: %s\n", input);
            exit(1);
          }
          rpn_push(rpn_s, val);
          fnc_math(rpn_s, decl);
        } else if ((mpp = lookup(hashtab, input)) != NULL) {
          // temp = atof(mpp->value);
          // printf("Accessed variable %s: %lf\n", input, temp);
          rpn_push(rpn_s, mpp->value);
        } else {
          printf("Invalid input at: %s\n", input);
          exit(1);
        }
        break;
      case NUMBER:
        temp = atof(input);
        rpn_push(rpn_s, temp);
        break;
      case DECLARATION:
        if (sscanf(input, "%[^=0-9-.]=%lf", decl, &val) == 2) {
          /* declaration */
          sscanf(input, "%*[^=]=%s", sval);
          // install
          if (getop_numeric(sval) == INVALID) {
            // error
            printf("Invalid input at: %s\n", input);
            exit(1);
          }
          install(hashtab, decl, val);
        } else {
          printf("Invalid input at: %s\n", input);
          exit(1);
        }
        break;
      case '+':
        temp = rpn_pop(rpn_s);
        rpn_push(rpn_s, rpn_pop(rpn_s) + temp);
        break;
      case '-':
        temp = rpn_pop(rpn_s);
        rpn_push(rpn_s, rpn_pop(rpn_s) - temp);
        break;
      case '/':
        temp = rpn_pop(rpn_s);
        if (temp == 0) {
          rpn_push(rpn_s, temp);
          printf("0 divisor\n");
          exit(1);
        }
        rpn_push(rpn_s, rpn_pop(rpn_s) / temp);
        break;
      case '*':
        temp = rpn_pop(rpn_s);
        rpn_push(rpn_s, rpn_pop(rpn_s) * temp);
        break;
      case INVALID:
        break;
      case '\n':
        printf("result: %lf\n", rpn_pop(rpn_s));
        break;
      default:
        break;
    }
    if (
        op == '+' ||
        op == '-' ||
        op == '/' ||
        op == '*')
      printf("Value: %lf\n", rpn_head(rpn_s));
  }
}

char getop_numeric(char* input) {
  char c;
  if ((c = *input) == '-')
    if (!isdigit(c = *(++input)) && c != '.') return '-';
  if (isdigit(c = *input))
    while ((c = *(++input)) != '\0');
  if ((c = *input) == '.')
    while ((c = *input++) != '\0');
  if ((c = *input) == '\0') return NUMBER;
  if ((c = *input) == '+') return '+';
  if ((c = *input) == '-') return '-';
  if ((c = *input) == '/') return '/';
  if ((c = *input) == '*') return '*';
  return INVALID;
}

char getop(char* input) {
  char c;
  // c = *input;
  if (islower(c = *input))
    if ((c = *(++input)) != '\0') {
      while ((c = *input++))
        if (c == '=')
          return DECLARATION;
      return NAME;
    } else
      return NAME;

  return getop_numeric(&c);
}