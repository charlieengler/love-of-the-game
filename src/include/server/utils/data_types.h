#ifndef DATA_TYPES_H
#define DATA_TYPES_H

// ----- HASHMAP START -----
struct hashmap {
    char **keys;
    void **values;

    int num_allocated;
    int num_entries;
};

#define HASHMAP_GROW_MULTIPLIER 2

int hashmap_add(struct hashmap **map, char *key, void *value);
int hashmap_get(struct hashmap *map, char *key);
int hashmap_remove(struct hashmap **map, char *key);
// ----- HASHMAP END -----

// ----- LINKED LIST START -----
struct linked_list {
    struct linked_list_value *head;
    struct linked_list_value *tail;
};

struct linked_list_value {
    struct linked_list_value *prev;
    void *value;
    struct linked_list_value *next;
};

struct linked_list *linked_list_create();
int linked_list_prepend(struct linked_list *ll, void *value);
int linked_list_append(struct linked_list *ll, void *value);
int linked_list_insert(struct linked_list *ll, struct linked_list_value *prev, void *value, struct linked_list_value *next);
int linked_list_remove(struct linked_list *ll, struct linked_list_value *ll_val);
int linked_list_destroy(struct linked_list *ll);
// ----- LINKED LIST END -----

#endif // DATA_TYPES_H
