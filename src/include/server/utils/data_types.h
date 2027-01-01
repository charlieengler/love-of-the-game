#ifndef DATA_TYPES_H
#define DATA_TYPES_H

struct hashmap {
    char **keys;
    void **values;

    int num_allocated;
    int num_entries;
};

#define HASHMAP_GROW_MULTIPLIER 2

int hashmap_add_value(struct hashmap **map, char *key, void *value);
int hashmap_get_value(struct hashmap *map, char *key);
int hashmap_remove_value(struct hashmap **map, char *key);

#endif // DATA_TYPES_H
