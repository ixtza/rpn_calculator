#include <stdlib.h>
#include <string.h>

#include "calculator.h"

mymap* mymap_new() {
  mymap* mp = (mymap*)malloc(sizeof(mymap));
  return mp;
}

mymap** hashtab_new() {
  mymap** ht = (mymap**)malloc(sizeof(mymap*) * HASHSIZE);
  return ht;
}

unsigned hash(char* key) {
  unsigned hashval;
  for (hashval = 0; *key != '\0'; key++)
    hashval = *key + 31 * hashval;
  return hashval % HASHSIZE;
}

mymap* lookup(mymap* hashtab[], char* key) {
  mymap* mp;
  for (mp = hashtab[hash(key)]; mp != NULL; mp = mp->next)
    if (!strcmp(mp->key, key)) {
      return mp;
    }
  return NULL;
}

mymap* mallocmap() {
  return (mymap*)malloc(sizeof(mymap));
}

void freemap(mymap* map) {
  free(map->key);
  // free(map->value);
  free(map);
}

mymap* install(mymap* hashtab[], char* key, double value) {
  mymap* mp;
  unsigned hashval;
  if ((mp = lookup(hashtab, key)) == NULL) {
    mp = (mymap*)malloc(sizeof(mymap));
    if ((mp->key = strdup(key)) == NULL) return NULL;
    hashval = hash(mp->key);
    mp->next = hashtab[hashval];
    hashtab[hashval] = mp;
  }
  mp->value = value;
  // } else
  //   free((void*)mp->value);
  // if ((mp->value = strdup(value)) == NULL)
  //   return NULL;
  return mp;
}