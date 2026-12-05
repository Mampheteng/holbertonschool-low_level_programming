#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - initializes a store
 * @st: pointer to the store
 *
 * Return: nothing
 */
void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

/**
 * store_add - adds a session to the store
 * @st: pointer to the store
 * @s: session to add
 *
 * Return: 1 on success, 0 on failure
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (!s)
		return (0);

	if (!st || !s->id)
	{
		session_destroy(s);
		return (0);
	}

	cur = st->head;
	while (cur)
	{
		if (cur->sess == s)
			return (0);

		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, s->id) == 0)
		{
			session_destroy(s);
			return (0);
		}

		cur = cur->next;
	}

	n = (node_t *)malloc(sizeof(*n));
	if (!n)
	{
		session_destroy(s);
		return (0);
	}

	n->sess = s;
	n->next = st->head;
	st->head = n;

	return (1);
}

/**
 * store_get - retrieves a session from the store
 * @st: pointer to the store
 * @id: session identifier
 *
 * Return: pointer to the session, or NULL if not found
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return (NULL);

	cur = st->head;
	while (cur)
	{
		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, id) == 0)
			return (cur->sess);

		cur = cur->next;
	}

	return (NULL);
}

/**
 * store_delete - deletes a session from the store
 * @st: pointer to the store
 * @id: session identifier
 * @out: optional pointer to the deleted session
 *
 * Return: 1 if deleted, 0 if not found
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;

	if (out)
		*out = NULL;

	if (!st || !id)
		return (0);

	prev = NULL;
	cur = st->head;

	while (cur)
	{
		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, id) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;

			if (out)
				*out = cur->sess;
			else
				session_destroy(cur->sess);

			cur->sess = NULL;
			cur->next = NULL;
			free(cur);

			return (1);
		}

		prev = cur;
		cur = cur->next;
	}

	return (0);
}


/**
 * store_destroy - destroys the store and its sessions
 * @st: pointer to the store
 *
 * Return: nothing
 */
void store_destroy(store_t *st)
{
	node_t *cur, *next;
	session_t *s;

	if (!st)
		return;

	cur = st->head;
	st->head = NULL;

	while (cur)
	{
		next = cur->next;

		cur->next = NULL;
		s = cur->sess;
		cur->sess = NULL;

		session_destroy(s);
		free(cur);

		cur = next;
	}
}

