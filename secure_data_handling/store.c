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
 * node_create - allocates a list node wrapping a session
 * @s: session pointer
 *
 * Return: pointer to new node_t, or NULL on failure
 */
static node_t *node_create(session_t *s)
{
	node_t *n;

	n = malloc(sizeof(*n));
	if (n == NULL)
		return (NULL);
	n->sess = s;
	n->next = NULL;
	return (n);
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
		if (cur->sess != NULL && cur->sess->id != NULL &&
		    strcmp(cur->sess->id, s->id) == 0)
			return (0);
		cur = cur->next;
	}
	n = node_create(s);
	if (n == NULL)
		return (0);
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
