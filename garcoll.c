

#include "philo.h"




#include "philo.h"


t_allo	**get_head(void)
{
	static t_allo	*head;

	return (&head);
}

t_allo	*gc_create_node(void *ptr)
{
	t_allo	*new_node;

	new_node = malloc(sizeof(t_allo));
	if (!new_node)
		return (printf("malloc error \n"), NULL);
	new_node->p = ptr;
	new_node->next = NULL;
	return (new_node);
}

void	gc_add_node(t_allo *new_node)
{
	t_allo	**head;
	t_allo	*tmp;

	head = get_head();
	if (!new_node)
		return ;
	if (!*head)
	{
		*head = new_node;
		return ;
	}
	tmp = *head;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new_node;
}

void	gc_free_all(void)
{
	t_allo	**head;
	t_allo	*current;
	t_allo	*next;

	head = get_head();
	current = *head;
	while (current)
	{
		next = current->next;
		if (current->p)
			free(current->p);
		free(current);
		current = next;
	}
	*head = NULL;
}

void	*gar_coll(int size, int flag)
{
	void	*ptr;
	t_allo	*node;

	if (!flag)
		return (gc_free_all(), NULL);
	ptr = malloc(size);
	if (!ptr)
		return (printf("malloc error \n"), exit(1), NULL);
	node = gc_create_node(ptr);
	if (!node)
		return (free(ptr), NULL);
	gc_add_node(node);
	return (ptr);
}
