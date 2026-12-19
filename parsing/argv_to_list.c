/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   argv_to_list.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohilmi <sohilmi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 22:56:48 by sohilmi           #+#    #+#             */
/*   Updated: 2026/12/14 19:14:56 by sohilmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_array(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free (arr);
}

static void	free_input(t_input *list)
{
	t_input	*save;

	while (list)
	{
		save = list;
		list = list->next;
		free(save->s);
		free(save);
	}
}

static t_input	*addnode(char *str)
{
	t_input	*node;

	node = malloc(sizeof(t_input));
	if (!node)
		return (NULL);
	node->s = str;
	node->next = NULL;
	return (node);
}

static int	join_list(t_input **head, t_input **list, char *str)
{
	if (*head == NULL)
	{
		*head = addnode(str);
		if (!*head)
			return (1);
		*list = *head;
		return (0);
	}
	(*list)->next = addnode(str);
	if (!(*list)->next)
		return (1);
	*list = (*list)->next;
	return (0);
}

t_input	*argv_to_list(char **argv)
{
	int		i;
	int		j;
	char	**arr;
	t_input	*head;
	t_input	*list;

	i = 0;
	head = NULL;
	while (argv[i])
	{
		arr = ft_split((const char *)argv[i], 32);
		if (!arr)
			return (free_input(head), NULL);
		if (!arr[0])
			return (free_array(arr), free_input(head), NULL);
		j = 0;
		while (arr[j])
		{
			if (join_list(&head, &list, arr[j]))
				return (free_input(head), free_array(arr), NULL);
			j++;
		}
		free(arr);
		i++;
	}
	return (head);
}
