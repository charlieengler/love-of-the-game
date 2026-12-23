#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../include/router.h"

#include "../include/logging.h"

#include "../include/server/games/games.h"
#include "../include/server/users/users.h"

#include "../include/server/utils/json.h"

static int split_string(char *input, char delimiter) {
    char *current_char = input;
    int num_chars = 0;
    while (*current_char) {
        if (*current_char == delimiter || *current_char == 0)
            return num_chars;

        num_chars++;
        current_char++;
    }

    return -1;
}

int route_get(char *trimmed_path, char *full_path, char **send_buffer, char **content_type) {
    *send_buffer = NULL;

    if (strcmp(trimmed_path, "/") == 0 || strcmp(trimmed_path, "/index.html") == 0) {
        full_path = CLIENT_BASE_PATH INDEX_FILE;
    }

    if (access(full_path, F_OK) != 0) {
        printd("file %s doesn't exist on server\n", full_path);

        *send_buffer = generate_json_error_string(NULL, 404, "Not found");

        return 404;
    }

    long send_length = 0;
    FILE *send_file = fopen(full_path, "rb");

    if (send_file) {
        fseek(send_file, 0, SEEK_END);

        send_length = ftell(send_file);

        fseek(send_file, 0, SEEK_SET);

        *send_buffer = (char *)malloc((send_length + strlen("\r\n\r\n") + 1) * sizeof(char));
        fread(*send_buffer, sizeof(char), send_length, send_file);

        (*send_buffer)[send_length] = '\0';

        fclose(send_file);

        strcat(*send_buffer, "\r\n\r\n\0");
    } else {
        printd("unable to open send_file %s\n", full_path);

        *send_buffer = generate_json_error_string(NULL, 500, "Internal error");

        return 500;
    }

    const char *text_str = "Content-Type: text/";
    int type_offset = split_string(trimmed_path, '.') + 1;

    char *type = &trimmed_path[type_offset];
    if (!strcmp(type, "js")) {
        type = "javascript";
    }

    int type_length = strlen(type);
    const char *end_str = "; charset=UTF-8\r\n";

    *content_type = (char *)malloc(strlen(text_str) + type_length + strlen(end_str) + 1);
    strcpy(*content_type, text_str);
    strcat(*content_type, type);
    strcat(*content_type, end_str);
    (*content_type)[strlen(text_str) + type_length + strlen(end_str)] = '\0';

    return 200;
}

int route_post(char *path, char *data, char **send_buffer) {
    *send_buffer = NULL;

    char *route = NULL;
    if ((route = strstr(path, "routes/games/")) != NULL) {
        return route_game(route + strlen("routes/games/"), data, send_buffer);
    } else if ((route = strstr(path, "routes/users/")) != NULL) {
        return route_users(route + strlen("routes/users/"), data, send_buffer);
    }

    *send_buffer = generate_json_error_string(NULL, 404, "Not found");

    return 404;
}
