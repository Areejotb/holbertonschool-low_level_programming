#include "hash_tables.h"
#include <stdlib.h>
#include <string.h>

/**
 * create_node - allocates and initializes a new hash_node_t
 * @key: key string
 * @value: value string to duplicate
 * @next: pointer to next node
 *
 * Return: pointer to new node, or NULL on failure
 */
static hash_node_t *create_node(const char *key, const char *value,
					hash_node_t *next)
{
	hash_node_t *node;
	char *key_copy, *val_copy;

	val_copy = strdup(value);
	if (val_copy == NULL)
		return (NULL);
	key_copy = strdup(key);
	if (key_copy == NULL)
	{
		free(val_copy);
		return (NULL);
	}
	node = malloc(sizeof(hash_node_t));
	if (node == NULL)
	{
		free(key_copy);
		free(val_copy);
		return (NULL);
	}
	node->key = key_copy;
	node->value = val_copy;
	node->next = next;
	return (node);
}

/**
 * hash_table_set - adds an element to the hash table
 * @ht: the hash table to add or update the key/value to
 * @key: the key (cannot be an empty string)
 * @value: the value associated with the key
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *curr, *new_node;
	char *val_copy;

	if (ht == NULL || ht->array == NULL || ht->size == 0)
		return (0);
	if (key == NULL || *key == '\0' || value == NULL)
		return (0);
	index = key_index((const unsigned char *)key, ht->size);
	curr = ht->array[index];
	while (curr != NULL)
	{
		if (strcmp(curr->key, key) == 0)
		{
			val_copy = strdup(value);
			if (val_copy == NULL)
				return (0);
			free(curr->value);
			curr->value = val_copy;
			return (1);
		}
		curr = curr->next;
	}
	new_node = create_node(key, value, ht->array[index]);
	if (new_node == NULL)
		return (0);
	ht->array[index] = new_node;
	return (1);
}
