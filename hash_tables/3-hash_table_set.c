
#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * update_value - Updates the value of an existing key
 * @head: Pointer to the first node
 * @key: Key to search for
 * @value: New value
 *
 * Return: 1 if updated, 0 if key was not found
 */
int update_value(hash_node_t *head, const char *key, char *value)
{
	while (head != NULL)
	{
		if (strcmp(head->key, key) == 0)
		{
			free(head->value);
			head->value = value;
			return (1);
		}
		head = head->next;
	}
	return (0);
}

/**
 * create_node - Creates and inserts a new node
 * @head: Pointer to the head of the list
 * @key: Key to store
 * @value: Value to store
 *
 * Return: 1 if successful, 0 otherwise
 */
int create_node(hash_node_t **head, const char *key, char *value)
{
	hash_node_t *new_node;

	new_node = malloc(sizeof(hash_node_t));
	if (new_node == NULL)
		return (0);

	new_node->key = strdup(key);
	if (new_node->key == NULL)
	{
		free(new_node);
		return (0);
	}

	new_node->value = value;
	new_node->next = *head;
	*head = new_node;

	return (1);
}

/**
 * hash_table_set - Adds or updates an element in a hash table
 * @ht: The hash table to add or update
 * @key: The key (cannot be empty)
 * @value: The value associated with the key
 *
 * Return: 1 if successful, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	char *value_copy;

	if (ht == NULL || key == NULL || *key == '\0' || value == NULL)
		return (0);

	value_copy = strdup(value);
	if (value_copy == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);

	if (update_value(ht->array[index], key, value_copy))
		return (1);

	if (create_node(&ht->array[index], key, value_copy))
		return (1);

	free(value_copy);
	return (0);
}

