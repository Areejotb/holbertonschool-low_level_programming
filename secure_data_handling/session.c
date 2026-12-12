#include "store.h"
#include <stdlib.h>
#include <string.h>

/**
 * dup_str - safely duplicates a string using malloc
 * @src: source string
 *
 * Return: newly allocated copy, or NULL on failure
 */
static char *dup_str(const char *src)
{
	char *copy;
	size_t len;

	if (src == NULL)
		return (NULL);
	len = strlen(src);
	copy = malloc(len + 1);
	if (copy == NULL)
		return (NULL);
	memcpy(copy, src, len + 1);
	return (copy);
}

/**
 * session_create - allocates and initializes a session
 * @id: non-empty session identifier
 * @data: optional initial payload
 *
 * Return: pointer to new session_t, or NULL on failure
 */
session_t *session_create(const char *id, const char *data)
{
	session_t *s;

	if (id == NULL || *id == '\0')
		return (NULL);
	s = malloc(sizeof(session_t));
	if (s == NULL)
		return (NULL);
	s->id = dup_str(id);
	if (s->id == NULL)
	{
		free(s);
		return (NULL);
	}
	s->data = NULL;
	if (data != NULL)
	{
		s->data = dup_str(data);
		if (s->data == NULL)
		{
			free(s->id);
			free(s);
			return (NULL);
		}
	}
	return (s);
}

/**
 * session_set_data - replaces session payload safely
 * @s: target session
 * @data: new payload string (may be NULL to clear)
 *
 * Return: 1 on success, 0 on invalid input or allocation failure
 */
int session_set_data(session_t *s, const char *data)
{
	char *new_data = NULL;

	if (s == NULL)
		return (0);
	if (data != NULL)
	{
		new_data = dup_str(data);
		if (new_data == NULL)
			return (0);
	}
	free(s->data);
	s->data = new_data;
	return (1);
}

/**
 * session_clear_data - frees and resets session payload to NULL
 * @s: target session
 */
void session_clear_data(session_t *s)
{
	if (s == NULL)
		return;
	free(s->data);
	s->data = NULL;
}

/**
 * session_destroy - frees all memory owned by a session
 * @s: session to destroy
 */
void session_destroy(session_t *s)
{
	if (s == NULL)
		return;
	free(s->id);
	s->id = NULL;
	session_clear_data(s);
	free(s);
}
