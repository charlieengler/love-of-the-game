#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "../../../include/logging.h"

#include "../../../include/server/utils/data_types.h"
#include "../../../include/server/utils/json.h"

#include "./internal.h"

char *json_value_to_string(struct json_value *json_val) { return json_value_to_string_helper(json_val, 0); }

int destroy_json_string(char *str) {
    int output = 0;

    free(str);

    return output;
}

int destroy_json_number(struct json_number *json_num) {
    int output = 0;

    free(json_num);

    return output;
}

int destroy_json_object(struct json_object *json_obj) {
    int output = 0;

    for (int i = 0; i < json_obj->num_allocated; ++i) {
        if (!json_obj->keys[i]) {
            continue;
        }

        struct json_value *child_value = json_object_get_value(json_obj, json_obj->keys[i], NULL, -1);
        if (!child_value) {
            printd("could not find object value at key %s\n", json_obj->keys[i]);

            return -1;
        }

        free(json_obj->keys[i]);

        output = destroy_json_value(child_value);
        if (output) {
            printd("unable to destroy object value at key %s\n", json_obj->keys[i]);

            return output;
        }
    }

    free(json_obj->keys);
    free(json_obj->values);
    free(json_obj);

    return output;
}

int destroy_json_array(struct json_array *json_arr) {
    int output = 0;

    for (int i = 0; i < json_arr->length; ++i) {
        output = destroy_json_value(json_arr->values[i]);
        if (output) {
            printd("unable to destroy object value at position %d\n", i);

            return output;
        }
    }

    free(json_arr->values);
    free(json_arr);

    return output;
}

int destroy_json_value(struct json_value *json_val) {
    int output = 0;
    switch (json_val->type) {
    case JSON_STRING:
        output = destroy_json_string((char *)json_val->data);
        if (output) {
            printd("destroy_json_string() returned %d\n", output);

            return output;
        }
        break;

    case JSON_NUMBER:
        output = destroy_json_number((struct json_number *)json_val->data);
        if (output) {
            printd("destroy_json_number() returned %d\n", output);

            return output;
        }
        break;

    case JSON_OBJECT:
        output = destroy_json_object((struct json_object *)json_val->data);
        if (output) {
            printd("destroy_json_object() returned %d\n", output);

            return output;
        }
        break;

    case JSON_ARRAY:
        output = destroy_json_array((struct json_array *)json_val->data);
        if (output) {
            printd("destroy_json_array() returned %d\n", output);

            return output;
        }
        break;

    case JSON_TRUE:
    case JSON_FALSE:
    case JSON_NULL:
        goto out;

    case JSON_UNDEFINED:
    default:
        printd("JSON value had undefined type\n");

        goto out;
    }

out:
    free(json_val);

    return output;
}

struct json_value *create_string_json_value(char *str) {
    struct json_value *json_val = (struct json_value *)malloc(sizeof(struct json_value));

    json_val->type = JSON_STRING;
    json_val->data = malloc((strlen(str) + 1) * sizeof(char));
    strcpy(json_val->data, str);

    return json_val;
}

struct json_number *create_json_number() {
    struct json_number *json_num = (struct json_number *)malloc(sizeof(struct json_number));

    json_num->integer = 0;
    json_num->fraction = 0;
    json_num->exponent = 0;
    json_num->type = JSON_UNDEFINED_NUMBER;

    return json_num;
}

struct json_value *create_number_json_value(struct json_number **output, long long integer, long long fraction, long long exponent, enum json_number_types type) {
    struct json_value *json_val = (struct json_value *)malloc(sizeof(struct json_value));

    json_val->type = JSON_NUMBER;

    struct json_number *json_num = create_json_number();
    if (!json_num) {
        printd("create_json_number() returned NULL\n");

        free(json_val);

        return NULL;
    }

    json_num->type = type;
    json_num->integer = integer;
    json_num->fraction = fraction;
    json_num->exponent = exponent;

    json_val->data = json_num;

    if (output) {
        *output = json_num;
    }

    return json_val;
}

struct json_object *create_json_object() {
    struct json_object *json_obj = (struct json_object *)malloc(sizeof(struct json_object));

    json_obj->keys = (char **)calloc(JSON_OBJECT_DEFAULT_ALLOC, sizeof(char *));
    json_obj->values = (struct json_value **)malloc(JSON_OBJECT_DEFAULT_ALLOC * sizeof(struct json_value *));

    json_obj->num_entries = 0;
    json_obj->num_allocated = JSON_OBJECT_DEFAULT_ALLOC;

    return json_obj;
}

struct json_value *create_object_json_value(struct json_object **output, struct json_object *input) {
    struct json_value *json_val = (struct json_value *)malloc(sizeof(struct json_value));

    json_val->type = JSON_OBJECT;

    struct json_object *json_obj = create_json_object();
    if (input) {
        for (int i = 0; i < input->num_allocated; ++i) {
            if (!input->keys[i] || !input->values[i]) {
                continue;
            }

            if (json_object_add_value(&json_obj, input->keys[i], input->values[i], NULL, input->values[i]->type)) {
                printd("unable to add input value to new JSON object\n");
            }
        }
    }

    if (!json_obj) {
        printd("json_obj was NULL\n");

        free(json_val);

        return NULL;
    }

    json_val->data = json_obj;

    if (output) {
        *output = json_obj;
    }

    return json_val;
}

struct json_value *copy_json_value(struct json_value *input) {
    struct json_value *output;

    switch (input->type) {
    case JSON_UNDEFINED:
        printd("unknown JSON type\n");
        return NULL;
    case JSON_STRING:
        output = create_string_json_value((char *)input->data);

        break;
    case JSON_NUMBER:
        struct json_number *input_number = (struct json_number *)(input->data);

        output = create_number_json_value(NULL, input_number->integer, input_number->fraction, input_number->exponent, input_number->type);

        break;
    case JSON_OBJECT:
        struct json_object *input_object = (struct json_object *)input->data;

        output = create_object_json_value(NULL, input_object);

        break;
    case JSON_ARRAY:
        struct json_array *input_array = (struct json_array *)input->data;

        output = create_array_json_value(NULL, input_array);

        break;
    case JSON_TRUE:
        output = create_true_json_value();

        break;
    case JSON_FALSE:
        output = create_false_json_value();

        break;
    case JSON_NULL:
        output = create_null_json_value();

        break;
    }

    return output;
}

int json_object_add_value(struct json_object **json_obj, char *key, struct json_value *json_val, void **output_data, enum json_value_types expected_data_type) {
    // TODO: Use this pointer for hashmap_add_value call
    struct json_value *new_value = copy_json_value(json_val);

    int index = hashmap_add_value((struct hashmap **)json_obj, key, (void *)json_val);

    if (index == -1) {
        printd("hashmap_add_value() failed\n");

        return -1;
    }

    if ((int)expected_data_type != -1) {
        check_json_type((*json_obj)->values[index]->type, expected_data_type, return -1);
    }

    if (output_data) {
        *output_data = json_val->data;
    }

    return 0;
}

struct json_value *json_object_get_value(struct json_object *json_obj, char *key, void **output_data, enum json_value_types expected_data_type) {
    int index = hashmap_get_value((struct hashmap *)json_obj, key);

    if (index == -1) {
        printd("hashmap_get_value() failed\n");

        return NULL;
    }

    if (json_obj->values[index]->type != expected_data_type && expected_data_type != -1) {
        printd("data types do not match for key %s, expected %d, got %d\n", key, expected_data_type, json_obj->values[index]->type);

        return NULL;
    }

    if (output_data != NULL) {
        *output_data = json_obj->values[index]->data;
    }

    return json_obj->values[index];
}

int json_object_remove_value(struct json_object **json_obj, char *key) {
    if (hashmap_remove_value((struct hashmap **)json_obj, key) != -1) {
        return 0;
    }

    return -1;
}

struct json_array *create_json_array() {
    struct json_array *json_arr = (struct json_array *)malloc(sizeof(struct json_array));

    json_arr->values = NULL;
    json_arr->length = 0;

    return json_arr;
}

struct json_value *create_array_json_value(struct json_array **output, struct json_array *input) {
    struct json_value *json_val = (struct json_value *)malloc(sizeof(struct json_value));

    json_val->type = JSON_ARRAY;

    struct json_array *json_arr = create_json_array();
    if (input) {
        for (int i = 0; i < input->length; ++i) {
            struct json_value *input_value = input->values[i];

            if (json_array_add_value(&json_arr, input_value)) {
                printd("unable to add input value to new JSON object\n");
            }
        }
    }

    if (!json_arr) {
        printd("json_arr was NULL\n");

        free(json_val);

        return NULL;
    }

    json_val->data = json_arr;

    if (output) {
        *output = json_arr;
    }

    return json_val;
}

int json_array_add_value(struct json_array **json_arr, struct json_value *json_val) {
    struct json_value **new_values = (struct json_value **)malloc(((*json_arr)->length + 1) * sizeof(struct json_value *));
    memcpy(new_values, (*json_arr)->values, (*json_arr)->length * sizeof(struct json_value *));

    free((*json_arr)->values);

    (*json_arr)->values = new_values;

    (*json_arr)->values[(*json_arr)->length] = copy_json_value(json_val);

    ++((*json_arr)->length);

    return 0;
}

struct json_value *json_array_pop_value(struct json_array *json_arr) {
    if (json_arr->length == 0) {
        return NULL;
    }

    --(json_arr->length);

    struct json_value *json_val = json_arr->values[json_arr->length];

    struct json_value **new_values = (struct json_value **)malloc((json_arr->length) * sizeof(struct json_value *));
    memcpy(new_values, json_arr->values, (json_arr->length) * sizeof(struct json_value *));

    free(json_arr->values);

    json_arr->values = new_values;

    return json_val;
}

struct json_value *create_true_json_value() {
    struct json_value *json_val = (struct json_value *)malloc(sizeof(struct json_value));

    json_val->type = JSON_TRUE;
    json_val->data = NULL;

    return json_val;
}

struct json_value *create_false_json_value() {
    struct json_value *json_val = (struct json_value *)malloc(sizeof(struct json_value));

    json_val->type = JSON_FALSE;
    json_val->data = NULL;

    return json_val;
}

struct json_value *create_null_json_value() {
    struct json_value *json_val = (struct json_value *)malloc(sizeof(struct json_value));

    json_val->type = JSON_NULL;
    json_val->data = NULL;

    return json_val;
}
