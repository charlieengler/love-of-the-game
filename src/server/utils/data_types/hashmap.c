#include <stdlib.h>
#include <string.h>

#include "../../../include/logging.h"

#include "../../../include/server/utils/data_types.h"

// TODO: Temporary
typedef unsigned long uint64_t;

// Credit: dbj2 by Dan Bernstein
static uint64_t hash(unsigned char *str) {
    unsigned long final = 5381;
    int c;

    while ((c = *str++))
        final = ((final << 5) + final) + c; // hash * 33 + c

    return final;
}

// static int hashmap_grow(struct hashmap **map) {
//     int new_size = ((*map)->num_allocated + 1) * HASHMAP_GROW_MULTIPLIER;
//     char **new_keys = (char **)calloc(new_size, sizeof(char *));
//
//     memcpy(new_keys, (*map)->keys, (*map)->num_entries * sizeof(char *));
//
//     free((*map)->keys);
//
//     void **new_values = (void **)malloc(new_size * sizeof(void *));
//
//     memcpy(new_values, (*map)->values, (*map)->num_entries * sizeof(void *));
//
//     free((*map)->values);
//
//     (*map)->keys = new_keys;
//     (*map)->values = new_values;
//     (*map)->num_allocated = new_size;
//
//     return new_size;
// }

static int hashmap_grow(struct hashmap **map) {
    int new_size = ((*map)->num_allocated + 1) * HASHMAP_GROW_MULTIPLIER;
    char **new_keys = (char **)calloc(new_size, sizeof(char *));

    memcpy(new_keys, (*map)->keys, (*map)->num_entries * sizeof(char *));

    free((*map)->keys);

    void **new_values = (void **)malloc(new_size * sizeof(void *));

    memcpy(new_values, (*map)->values, (*map)->num_entries * sizeof(void *));

    free((*map)->values);

    (*map)->keys = new_keys;
    (*map)->values = new_values;
    (*map)->num_allocated = new_size;

    return new_size;
}

int hashmap_add_value(struct hashmap **map, char *key, void *value) {
    if ((*map)->num_entries == (*map)->num_allocated) {
        int new_size = hashmap_grow(map);

        if (new_size == 0) {
            printd("grown hashmap had size zero\n");

            return -1;
        } else if (new_size <= (*map)->num_allocated) {
            printd("grown hashmap new_size (%d) is the same as or less than the previous size (%d)\n", new_size, (*map)->num_allocated);

            return -1;
        }
    }

    int index = hash((unsigned char *)key) % (*map)->num_allocated;
    int num_loops = 0;
    while ((*map)->keys[index]) {
        if (index < (*map)->num_allocated - 1) {
            ++index;
        } else {
            index = 0;
        }

        ++num_loops;

        if (num_loops > (*map)->num_allocated) {
            printd("unable to add value to JSON object, the object didn't grow\n");

            return -1;
        }
    }

    (*map)->keys[index] = (char *)calloc(strlen(key) + 1, sizeof(char));
    strcpy((*map)->keys[index], key);
    (*map)->values[index] = value;

    ++((*map)->num_entries);

    if ((*map)->num_entries == -1) {
        printd("unable to add value to hashmap, it's completely full somehow\n");

        return -1;
    }

    return index;
}

int hashmap_get_value(struct hashmap *map, char *key) {
    if (map->num_entries == 0) {
        printd("unable to find value at %s in hashmap, hashmap was empty\n", key);

        return -1;
    }

    int index = hash((unsigned char *)key) % map->num_allocated;
    int num_loops = 0;
    while (1) {
        ++num_loops;

        if (num_loops >= map->num_allocated) {
            printd("unable to find value at %s in hashmap\n", key);

            return -1;
        }

        if (index > map->num_allocated - 1) {
            index = 0;
        }

        if (!map->keys[index]) {
            ++index;

            continue;
        }

        if (strcmp(map->keys[index], key) == 0) {
            return index;
        }

        ++index;
    }

    return -1;
}

int hashmap_remove_value(struct hashmap **map, char *key) {
    int index = hashmap_get_value(*map, key);

    if (index == -1) {
        printd("unable to find value for removal at %s in hashmap", key);

        return -1;
    }

    free((*map)->keys[index]);
    (*map)->keys[index] = NULL;

    free((*map)->values[index]);
    (*map)->values[index] = NULL;

    --((*map)->num_entries);

    return index;
}
