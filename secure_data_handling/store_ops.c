#include "store.h"
#include <stdlib.h>
#include <string.h>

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
