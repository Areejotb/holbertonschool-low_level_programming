#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * shash_table_create - creates a sorted hash table
 * @size: size of the array
 *
 * Return: pointer to the new table, or NULL on failure
 */
shash_table_t *shash_table_create(unsigned long int size)
{
	shash_table_t *ht;

	if (size == 0)
		return (NULL);
	ht = malloc(sizeof(shash_table_t));
	if (ht == NULL)
		return (NULL);
	ht->array = calloc(size, sizeof(shash_node_t *));
	if (ht->array == NULL)
	{
		free(ht);
		return (NULL);
	}
	ht->size = size;
	ht->shead = NULL;
	ht->stail = NULL;
	return (ht);
}

/**
 * sorted_insert - inserts a node in the sorted list
 * @ht: the hash table
 * @node: the node to insert
 */
static void sorted_insert(shash_table_t *ht, shash_node_t *node)
{
	shash_node_t *cur = ht->shead;

	while (cur != NULL && strcmp(cur->key, node->key) < 0)
		cur = cur->snext;
	node->snext = cur;
	node->sprev = cur == NULL ? ht->stail : cur->sprev;
	if (node->sprev == NULL)
		ht->shead = node;
	else
		node->sprev->snext = node;
	if (cur == NULL)
		ht->stail = node;
	else
		cur->sprev = node;
}

/**
 * shash_table_set - adds or updates an element
 * @ht: the hash table
 * @key: the key, not empty
 * @value: the value
 *
 * Return: 1 on success, 0 on failure
 */
int shash_table_set(shash_table_t *ht, const char *key, const char *value)
{
	shash_node_t *node;
	unsigned long int index;
	char *copy;

	if (ht == NULL || key == NULL || *key == '\0' || value == NULL)
		return (0);
	index = key_index((const unsigned char *)key, ht->size);
	copy = strdup(value);
	if (copy == NULL)
		return (0);
	for (node = ht->array[index]; node != NULL; node = node->next)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = copy;
			return (1);
		}
	}
	node = malloc(sizeof(shash_node_t));
	if (node == NULL)
	{
		free(copy);
		return (0);
	}
	node->key = strdup(key);
	if (node->key == NULL)
	{
		free(copy);
		free(node);
		return (0);
	}
	node->value = copy;
	node->next = ht->array[index];
	ht->array[index] = node;
	sorted_insert(ht, node);
	return (1);
}

/**
 * shash_table_get - retrieves the value of a key
 * @ht: the hash table
 * @key: the key
 *
 * Return: the value, or NULL if not found
 */
char *shash_table_get(const shash_table_t *ht, const char *key)
{
	shash_node_t *node;

	if (ht == NULL || key == NULL || *key == '\0')
		return (NULL);
	node = ht->array[key_index((const unsigned char *)key, ht->size)];
	while (node != NULL)
	{
		if (strcmp(node->key, key) == 0)
			return (node->value);
		node = node->next;
	}
	return (NULL);
}

/**
 * shash_table_print - prints the table in sorted order
 * @ht: the hash table
 */
void shash_table_print(const shash_table_t *ht)
{
	shash_node_t *node;

	if (ht == NULL)
		return;
	printf("{");
	for (node = ht->shead; node != NULL; node = node->snext)
	{
		if (node != ht->shead)
			printf(", ");
		printf("'%s': '%s'", node->key, node->value);
	}
	printf("}\n");
}

/**
 * shash_table_print_rev - prints the table in reverse order
 * @ht: the hash table
 */
void shash_table_print_rev(const shash_table_t *ht)
{
	shash_node_t *node;

	if (ht == NULL)
		return;
	printf("{");
	for (node = ht->stail; node != NULL; node = node->sprev)
	{
		if (node != ht->stail)
			printf(", ");
		printf("'%s': '%s'", node->key, node->value);
	}
	printf("}\n");
}

/**
 * shash_table_delete - deletes a sorted hash table
 * @ht: the hash table
 */
void shash_table_delete(shash_table_t *ht)
{
	shash_node_t *node, *next;

	if (ht == NULL)
		return;
	for (node = ht->shead; node != NULL; node = next)
	{
		next = node->snext;
		free(node->key);
		free(node->value);
		free(node);
	}
	free(ht->array);
	free(ht);
}
