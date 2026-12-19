/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohilmi <sohilmi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 14:53:00 by sohilmi           #+#    #+#             */
/*   Updated: 2026/12/14 18:43:40 by sohilmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	the_initialization(t_flags *flag)
{
	flag->simple = 0;
	flag->medium = 0;
	flag->complex = 0;
	flag->adaptive = 0;
	flag->bench = 0;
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

static int	append_new_list(t_stack **head, t_stack **list, int n)
{
	if (*head == NULL)
	{
		*head = create_node(n);
		if (!*head)
			return (1);
		*list = *head;
		return (0);
	}
	(*list)->next = create_node(n);
	if (!(*list)->next)
		return (1);
	*list = (*list)->next;
	return (0);
}

static t_stack	*complete_process(t_input *input, t_flags *flag)
{
	ssize_t	n;
	t_stack	*head;
	t_stack	*list;
	t_input	*save;

	head = NULL;
	list = NULL;
	save = input;
	the_initialization(flag);
	while (input)
	{
		n = super_atoi(input->s);
		if (n != __MAX)
		{
			if (append_new_list(&head, &list, n))
				return (free_input(save), free_list(head), NULL);
		}
		else if (get_flags(input->s, flag))
			return (free(flag), free_input(save), free_list(head), NULL);
		input = input->next;
	}
	if (!head)
		return (free(flag), free_input(save), NULL);
	return (head);
}

t_stack	*parsing(char **argv, t_flags **x00_flag)
{
	t_input	*input;
	t_stack	*head;
	t_flags	*flag;

	input = argv_to_list(argv);
	if (!input)
		return (NULL);
	flag = malloc(sizeof(t_flags));
	if (!flag)
		return (free_input(input), NULL);
	head = complete_process(input, flag);
	if (!head)
		return (NULL);
	*x00_flag = flag;
	return (free_input(input), head);
}
