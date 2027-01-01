#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../../include/server/utils/old_http_header.h"

// GET /games/blackjack.html HTTP/1.1
// Host: localhost:3000
// User-Agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:134.0) Gecko/20100101 Firefox/134.0
// Accept: text/html,application/xhtml+xml,application/xml;q=0.9,*\/*;q=0.8
// Accept-Language: en-US,en;q=0.5
// Accept-Encoding: gzip, deflate, br, zstd
// Connection: keep-alive
// Upgrade-Insecure-Requests: 1
// Sec-Fetch-Dest: document
// Sec-Fetch-Mode: navigate
// Sec-Fetch-Site: cross-site
// Priority: u=0

// POST /routes/games/blackjack/bet HTTP/1.1
// Host: localhost:3000
// User-Agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:134.0) Gecko/20100101 Firefox/134.0
// Accept: *\/*
// Accept-Language: en-US,en;q=0.5
// Accept-Encoding: gzip, deflate, br, zstd
// Referer: http://localhost:3000/games/blackjack.html
// Content-type: application/json
// Content-Length: 12
// Origin: http://localhost:3000
// Connection: keep-alive
// Sec-Fetch-Dest: empty
// Sec-Fetch-Mode: cors
// Sec-Fetch-Site: same-origin
// Priority: u=0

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

// TODO: This function fails when the name of the HTML file is longer than some amount of characters
//       (auth.html works, authenticate.html does not)
struct header parse_header(char *raw_header) {
    struct header return_header;
    return_header.method = "UNDEFINED";
    return_header.path = NULL;
    return_header.version = -1.0f;
    return_header.content_length = -1;

    char *copied_header = (char *)malloc((strlen(raw_header) + 2) * sizeof(char));
    strcpy(copied_header, raw_header);
    copied_header[strlen(raw_header)] = '\n';
    copied_header[strlen(raw_header) + 1] = 0;

    char **lines = (char **)malloc(sizeof(char *));

    char *current_char = copied_header;
    char *current_line = copied_header;
    int num_lines = 0;
    while (*current_char) {
        if (*current_char == '\n' || *current_char == 0) {
            *current_char = 0;

            char **new_lines = (char **)malloc((num_lines + 1) * sizeof(char *));
            for (int i = 0; i < num_lines; ++i) {
                new_lines[i] = lines[i];
            }

            new_lines[num_lines] = current_line;

            free(lines);
            lines = new_lines;

            ++num_lines;

            current_line = current_char + 1;
        }

        current_char++;
    }

    char **strings = (char **)malloc(sizeof(char *));
    int num_strings = 0;
    for (int i = 0; i < num_lines; i++) {
        char *line = lines[i];
        int offset = 0;
        while ((offset = split_string(line, ' ')) >= 0) {
            line[offset] = 0;

            char **new_strings = (char **)malloc((num_strings + 1) * sizeof(char *));
            for (int j = 0; j < num_strings; ++j) {
                new_strings[j] = strings[j];
            }

            new_strings[num_strings] = line;

            free(strings);
            strings = new_strings;

            ++num_strings;

            line += offset + 1;
        }

        char **new_strings = (char **)malloc((num_strings + 1) * sizeof(char *));
        for (int j = 0; j < num_strings; ++j) {
            new_strings[j] = strings[j];
        }

        new_strings[num_strings] = line;

        free(strings);
        strings = new_strings;

        ++num_strings;
    }

    // TODO: Don't use hard coded string indices
    return_header.method = (char *)calloc(strlen(strings[0] + 1), sizeof(char));
    strcpy(return_header.method, strings[0]);

    return_header.path = (char *)calloc(strlen(strings[1] + 1), sizeof(char));
    strcpy(return_header.path, strings[1]);

    char *version_string = strings[2] + split_string(strings[2], '/') + 1;
    return_header.version = atof(version_string);

    if (strcmp(return_header.method, "POST") == 0) {
        return_header.content_length = atoi(strings[29]);

        return_header.content = (char *)calloc(strlen(strings[num_strings - 1]) + 1, sizeof(char));
        strcpy(return_header.content, strings[num_strings - 1]);
    } else {
        return_header.content_length = 0;
        return_header.content = NULL;
    }

    // TODO: Free all of the lines as well
    free(lines);
    // TODO: Free all of the strings as well
    free(strings);
    free(copied_header);

    return return_header;
}

void print_header(struct header *input) {
    printf("---- HTTP HEADER ----\n");

    printf("    Method: %s\n", input->method);
    printf("    Path: %s\n", input->path);
    printf("    HTTP Version: %f\n", input->version);
    printf("    Content Length: %d\n", input->content_length);
}

void delete_header(struct header *input) {
    free(input->method);
    // TODO: Freeing the path causes a double free error on some POST requests
    // free(input->path);
    if (input->content_length > 0) {
        free(input->content);
    }
}
