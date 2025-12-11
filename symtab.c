#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtab.h"

static Symbol *head = NULL;

void symtab_init() {
    head = NULL;
}

int symtab_add(char *name) {
    // check duplicate
    Symbol *s = head;
    while (s != NULL) {
        if (strcmp(s->name, name) == 0) {
            return 0; // duplicate
        }
        s = s->next;
    }

    // add new symbol
    Symbol *newSym = malloc(sizeof(Symbol));
    newSym->name = strdup(name);
    newSym->initialized = 0;
    newSym->next = head;
    head = newSym;

    return 1;
}

Symbol* symtab_lookup(char *name) {
    Symbol *s = head;
    while (s != NULL) {
        if (strcmp(s->name, name) == 0)
            return s;
        s = s->next;
    }
    return NULL;
}
