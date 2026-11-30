#include <string.h>

#include "../../include/server/users/authenticate.h"
#include "../../include/server/users/users.h"

#include "../../include/server/database/database.h"

#include "../../include/server/utils/json.h"

int route_auth(char *function, char *data, char **send_buffer) {
    struct json_value *users_db = db_initialize("users");

    *send_buffer = NULL;

    int code = 404;

    if (strstr(function, "login") != NULL) {
        code = login_user(users_db, data, send_buffer);
    } else if (strstr(function, "find") != NULL) {
        code = find_user(users_db, data, send_buffer);
    } else if (strstr(function, "signup") != NULL) {
        code = create_user(users_db, data, send_buffer);
    } else if (strstr(function, "logout") != NULL) {
        code = logout_user(users_db, data, send_buffer);
    }

    // TODO: Maybe only save the db if no error code
    db_save(users_db, "users");

    if (code >= 400 && !*send_buffer) {
        *send_buffer = generate_json_error_string(NULL, 500, "Internal error");
    }

    return code;
}

int route_users(char *path, char *data, char **send_buffer) {
    char *route = NULL;
    if ((route = strstr(path, "auth/")) != NULL) {
        return route_auth(route + strlen("auth/"), data, send_buffer);
    }

    struct json_value *route_users_error_json = create_string_json_value("Unable to find users route");

    *send_buffer = generate_json_error_string(route_users_error_json, 404, "Not found");

    return 404;
}
