#ifndef SYMTAB_H
#define SYMTAB_H

typedef struct Symbol {
    char *name;
    int initialized;
    struct Symbol *next;
} Symbol;

void symtab_init();
int symtab_add(char *name);     // returns 1 if OK, 0 if duplicate
Symbol* symtab_lookup(char *name);

#endif
