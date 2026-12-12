#include "store.h"
#include <stdlib.h>
#include <string.h>

/**
 * find_index - finds index of session by id
 * @st: store pointer
 * @id: session id
 *
 * Return: index if found, or st->count if not found
 */
static size_t find_index(const store_t *st, const char *id)
{
	size_t i;

	if (st == NULL || st->items == NULL || id == NULL)
		return (0);
	for (i = 0; i < st->count; i++)
	{
		if (st->items[i] != NULL && strcmp(st->items[i]->id, id) == 0)
			return (i);
	}
	return (st->count);
}

/**
 * store_grow - expands store capacity when full
 * @st: store pointer
 *
 * Return: 1 on success, 0 on failure
 */
static int store_grow(store_t *st)
{
	size_t new_cap;
	session_t **new_items;

	new_cap = (st->capacity == 0) ? 4 : st->capacity * 2;
	new_items = realloc(st->items, sizeof(session_t *) * new_cap);
	if (new_items == NULL)
		return (0);
	st->items = new_items;
	st->capacity = new_cap;
	return (1);
}

/**
 * store_create - creates a session store
 * @initial_capacity: initial slot capacity
 *
 * Return: pointer to store_t, or NULL on failure
 */
store_t *store_create(size_t initial_capacity)
{
	store_t *st;
	size_t cap = (initial_capacity == 0) ? 4 : initial_capacity;

	st = malloc(sizeof(store_t));
	if (st == NULL)
		return (NULL);
	st->items = calloc(cap, sizeof(session_t *));
	if (st->items == NULL)
	{
		free(st);
		return (NULL);
	}
	st->count = 0;
	st->capacity = cap;
	return (st);
}

/**
 * store_insert - inserts a new unique session into store
 * @st: store pointer
 * @id: session id
 * @data: initial payload
 *
 * Return: 1 on success, 0 on duplicate/invalid/failure
 */
int store_insert(store_t *st, const char *id, const char *data)
{
	session_t *s;

	if (st == NULL || id == NULL || *id == '\0')
		return (0);
	if (find_index(st, id) < st->count)
		return (0);
	if (st->count >= st->capacity && !store_grow(st))
		return (0);
	s = session_create(id, data);
	if (s == NULL)
		return (0);
	st->items[st->count] = s;
	st->count += 1;
	return (1);
}

/**
 * store_get - retrieves session pointer by id
 * @st: store pointer
 * @id: session id
 *
 * Return: const pointer to session_t, or NULL if missing
 */
const session_t *store_get(const store_t *st, const char *id)
{
	size_t idx;

	if (st == NULL || id == NULL)
		return (NULL);
	idx = find_index(st, id);
	if (idx < st->count)
		return (st->items[idx]);
	return (NULL);
}

/**
 * store_update - updates payload of an existing session
 * @st: store pointer
 * @id: session id
 * @data: new payload
 *
 * Return: 1 on success, 0 if not found or on failure
 */
int store_update(store_t *st, const char *id, const char *data)
{
	size_t idx;

	if (st == NULL || id == NULL)
		return (0);
	idx = find_index(st, id);
	if (idx >= st->count)
		return (0);
	return (session_set_data(st->items[idx], data));
}

/**
 * store_delete - removes and frees a session by id
 * @st: store pointer
 * @id: session id
 *
 * Return: 1 if deleted, 0 if missing or invalid
 */
int store_delete(store_t *st, const char *id)
{
	size_t idx, i;

	if (st == NULL || st->items == NULL || id == NULL)
		return (0);
	idx = find_index(st, id);
	if (idx >= st->count)
		return (0);
	session_destroy(st->items[idx]);
	for (i = idx; i + 1 < st->count; i++)
		st->items[i] = st->items[i + 1];
	st->count -= 1;
	st->items[st->count] = NULL;
	return (1);
}

/**
 * store_clear - destroys all sessions while keeping store reusable
 * @st: store pointer
 */
void store_clear(store_t *st)
{
	size_t i;

	if (st == NULL || st->items == NULL)
		return;
	for (i = 0; i < st->count; i++)
	{
		session_destroy(st->items[i]);
		st->items[i] = NULL;
	}
	st->count = 0;
}

/**
 * store_destroy - frees all sessions and store structure
 * @st: store pointer
 */
void store_destroy(store_t *st)
{
	if (st == NULL)
		return;
	store_clear(st);
	free(st->items);
	free(st);
}
