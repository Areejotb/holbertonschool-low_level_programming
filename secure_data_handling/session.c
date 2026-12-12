#include "session.h"
#include <stdlib.h>
#include <string.h>

/**
 * dup_bytes - duplicates a byte buffer safely
 * @src: source buffer
 * @len: byte length
 *
 * Return: newly allocated buffer, or NULL on failure
 */
static unsigned char *dup_bytes(const unsigned char *src, size_t len)
{
	unsigned char *buf;

	if (len == 0)
		return (NULL);
	if (src == NULL)
		return (NULL);
	buf = malloc(len);
	if (buf == NULL)
		return (NULL);
	memcpy(buf, src, len);
	return (buf);
}

/**
 * dup_cstr - duplicates a C string safely
 * @src: source string
 *
 * Return: newly allocated copy, or NULL on failure
 */
static char *dup_cstr(const char *src)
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
 * @id: session identifier string
 * @uid: user identifier
 * @data: optional data buffer
 * @data_len: number of bytes in data
 *
 * Return: pointer to new session_t, or NULL on failure
 */
session_t *session_create(const char *id, unsigned int uid, const unsigned char *data, size_t data_len)
{
	session_t *s;

	if (id == NULL)
		return (NULL);
	if (data_len > 0 && data == NULL)
		return (NULL);
	s = malloc(sizeof(*s));
	if (s == NULL)
		return (NULL);
	s->id = dup_cstr(id);
	if (s->id == NULL)
	{
		free(s);
		return (NULL);
	}
	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;
	if (data_len > 0)
	{
		s->data = dup_bytes(data, data_len);
		if (s->data == NULL)
		{
			free(s->id);
			free(s);
			return (NULL);
		}
		s->data_len = data_len;
	}
	return (s);
}

/**
 * session_set_data - updates or clears session payload buffer safely
 * @s: target session
 * @data: new buffer or NULL
 * @data_len: length of new buffer (0 clears buffer)
 *
 * Return: 1 on success, 0 on invalid input or allocation failure
 */
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *new_buf = NULL;

	if (s == NULL)
		return (0);
	if (data_len > 0 && data == NULL)
		return (0);
	if (data_len > 0)
	{
		new_buf = dup_bytes(data, data_len);
		if (new_buf == NULL)
			return (0);
	}
	free(s->data);
	s->data = new_buf;
	s->data_len = (new_buf != NULL) ? data_len : 0;
	return (1);
}

/**
 * session_destroy - frees all resources owned by a session
 * @s: session pointer
 */
void session_destroy(session_t *s)
{
	if (s == NULL)
		return;
	free(s->id);
	s->id = NULL;
	free(s->data);
	s->data = NULL;
	s->data_len = 0;
	free(s);
}
