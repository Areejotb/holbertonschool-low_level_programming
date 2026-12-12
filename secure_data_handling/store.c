#include "store.h"
#include <stdlib.h>
#include <string.h>

/**
 * store_init - initializes a session store
 * @st: store pointer
 */
void store_init(store_t *st)
{
	if (st != NULL)
		st->head = NULL;
}

/**
 * store_add - inserts a session with unique id into store
 * @st: store pointer
 * @s: session pointer
 *
 * Return: 1 on success, 0 on failure or duplicate id
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (st == NULL || s == NULL || s->id == NULL)
		return (0);
	cur = st->head;
	while (cur != NULL)
	{
		if (cur->sess == s || (cur->sess != NULL &&
			cur->sess->id != NULL && strcmp(cur->sess->id, s->id) == 0))
		{
			session_destroy(s);
			return (0);
		}
		cur = cur->next;
	}
	n = malloc(sizeof(*n));
	if (n == NULL)
		return (0);
	n->sess = s;
	n->next = st->head;
	st->head = n;
	return (1);
}

/**
 * store_get - finds a session by id
 * @st: store pointer
 * @id: session id string
 *
 * Return: matching session_t pointer, or NULL if not found
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (st == NULL || id == NULL)
		return (NULL);
	cur = st->head;
	while (cur != NULL)
	{
		if (cur->sess != NULL && cur->sess->id != NULL &&
		    strcmp(cur->sess->id, id) == 0)
			return (cur->sess);
		cur = cur->next;
	}
	return (NULL);
}

/**
 * store_delete - removes a session by id and optionally transfers ownership
 * @st: store pointer
 * @id: session id string
 * @out: optional output pointer receiving removed session ownership
 *
 * Return: 1 if found and removed, 0 otherwise
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;

	if (st == NULL || id == NULL)
		return (0);
	prev = NULL;
	cur = st->head;
	while (cur != NULL)
	{
		if (cur->sess != NULL && cur->sess->id != NULL &&
		    strcmp(cur->sess->id, id) == 0)
		{
			if (prev != NULL)
				prev->next = cur->next;
			else
				st->head = cur->next;
			if (out != NULL)
				*out = cur->sess;
			else
				session_destroy(cur->sess);
			free(cur);
			return (1);
		}
		prev = cur;
		cur = cur->next;
	}
	return (0);
}

/**
 * store_destroy - frees all nodes and sessions in store
 * @st: store pointer
 */
void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (st == NULL)
		return;
	cur = st->head;
	while (cur != NULL)
	{
		next = cur->next;
		session_destroy(cur->sess);
		free(cur);
		cur = next;
	}
	st->head = NULL;
}
