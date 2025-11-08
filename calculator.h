// CALCULATOR OPS
#define NUMBER '0'
#define NAME 'n'
#define INVALID '?'
#define DECLARATION '='

#define TRUE 1
#define FALSE 0

#define MAXSIZE 500
#define HASHSIZE 101

// HASH
typedef struct mymap {
  struct mymap* next;
  char* key;
  float value;
} mymap;

typedef struct dictionary {
  mymap* mp;
  mymap* hashtab[HASHSIZE];
} dictionary;

dictionary* dictionary_new();
mymap* mymap_new();
mymap** hashtab_new();
mymap* install(mymap*[], char*, double);
mymap* lookup(mymap*[], char*);
int undef(mymap*[], char*);
mymap* mallocmap();
void freemap(mymap*);
unsigned hash(char*);

// RDP

typedef struct {
  double stack[MAXSIZE];
  int pos;
} rpn_stack;

char getop(char*);
char getop_numeric(char*);
void run_rpn();

rpn_stack* rpn_new();
double rpn_head(rpn_stack*);
double rpn_pop(rpn_stack*);
int rpn_push(rpn_stack*, double);
int rpn_isempty(rpn_stack*);
int rpn_declaration(rpn_stack*, mymap*[], char*);

// function
int fnc_math(rpn_stack*, char*);
// int fnc_declaration(mymap*[], mymap*, rpn_stack*, char*);