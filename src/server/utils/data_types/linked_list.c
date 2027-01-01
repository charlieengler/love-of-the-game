#include <stdlib.h>

#include "../../../include/logging.h"

#include "../../../include/server/utils/data_types.h"

struct linked_list *linked_list_create() {
    struct linked_list *ll = (struct linked_list *)malloc(sizeof(struct linked_list));

    ll->head = NULL;
    ll->tail = NULL;

    return ll;
}

static struct linked_list_value *new_linked_list_value(struct linked_list_value *prev, void *value, struct linked_list_value *next) {
    struct linked_list_value *new_ll_val = (struct linked_list_value *)malloc(sizeof(struct linked_list_value));

    new_ll_val->prev = prev;
    new_ll_val->value = value;
    new_ll_val->next = next;

    return new_ll_val;
}

int linked_list_prepend(struct linked_list *ll, void *value) {
    struct linked_list_value *new_ll_val = new_linked_list_value(NULL, value, ll->head);

    if (ll->head == NULL && ll->tail == NULL) {
        ll->head = new_ll_val;
        ll->tail = new_ll_val;
    } else {
        ll->head = new_ll_val;
    }

    return 0;
}

int linked_list_append(struct linked_list *ll, void *value) {
    struct linked_list_value *new_ll_val = new_linked_list_value(ll->tail, value, NULL);

    if (ll->head == NULL && ll->tail == NULL) {
        ll->head = new_ll_val;
        ll->tail = new_ll_val;
    } else {
        ll->tail = new_ll_val;
    }

    return 0;
}

int linked_list_insert(struct linked_list *ll, struct linked_list_value *prev, void *value, struct linked_list_value *next) {
    if (next == ll->head) {
        return linked_list_prepend(ll, value);
    }

    if (prev == ll->tail) {
        return linked_list_append(ll, value);
    }

    if (prev->next != next || next->prev != prev) {
        printd("attempting to insert between non-contiguous values\n");

        return -1;
    }

    struct linked_list_value *new_ll_val = new_linked_list_value(prev, value, next);

    prev->next = new_ll_val;
    next->prev = new_ll_val;

    return 0;
}

int linked_list_remove(struct linked_list *ll, struct linked_list_value *ll_val) {
    if (ll_val->prev) {
        ll_val->prev->next = ll_val->next;
    }

    if (ll_val->next) {
        ll_val->next->prev = ll_val->prev;
    }

    if (ll->head == ll_val) {
        ll->head = ll_val->next;
    }

    if (ll->tail == ll_val) {
        ll->tail = ll_val->prev;
    }

    free(ll_val->value);
    free(ll_val);

    return 0;
}

int linked_list_destroy(struct linked_list *ll) {
    struct linked_list_value *current_val = ll->head;
    while (current_val) {
        free(current_val->value);

        struct linked_list_value *next = current_val->next;

        free(current_val);

        current_val = next;
    }

    free(ll);

    return 0;
}
