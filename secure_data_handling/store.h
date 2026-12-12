#ifndef STORE_H
#define STORE_H

#include <stddef.h>

/**
 * struct session_s - represents a user session
 * @id: unique session identifier
 * @data: session payload string
 *
 * Description: holds session id and dynamically allocated data
 */
typedef struct session_s
{
	char *id;
	char *data;
} session_t;

/**
 * struct store_s - dynamic store of sessions
 * @items: array of session pointers
 * @count: current number of stored sessions
 * @capacity: allocated capacity of items array
 */
typedef struct store_s
{
	session_t **items;
	size_t count;
	size_t capacity;
} store_t;

session_t *session_create(const char *id, const char *data);
int session_set_data(session_t *s, const char *data);
void session_clear_data(session_t *s);
void session_destroy(session_t *s);

store_t *store_create(size_t initial_capacity);
int store_insert(store_t *st, const char *id, const char *data);
const session_t *store_get(const store_t *st, const char *id);
int store_update(store_t *st, const char *id, const char *data);
int store_delete(store_t *st, const char *id);
void store_clear(store_t *st);
void store_destroy(store_t *st);

#endif
