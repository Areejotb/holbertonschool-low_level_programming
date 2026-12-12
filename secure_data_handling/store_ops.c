#include "store.h"
#include <stdlib.h>
#include <string.h>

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
	size_t i;

	if (st == NULL || st->items == NULL || id == NULL)
		return (0);
	for (i = 0; i < st->count; i++)
	{
		if (st->items[i] != NULL && strcmp(st->items[i]->id, id) == 0)
			return (session_set_data(st->items[i], data));
	}
	return (0);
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
	size_t idx = st ? st->count : 0, i;

	if (st == NULL || st->items == NULL || id == NULL)
		return (0);
	for (i = 0; i < st->count; i++)
	{
		if (st->items[i] != NULL && strcmp(st->items[i]->id, id) == 0)
		{
			idx = i;
			break;
		}
	}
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
