/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abharrat <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 18:43:59 by abharrat          #+#    #+#             */
/*   Updated: 2026/12/19 18:44:00 by abharrat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_max_index_position(t_stack *stack)
{
	t_stack	*current;
	int		max;
	int		pos;
	int		max_pos;

	if (!stack)
		return (-1);
	current = stack;
	max = current->index;
	pos = 0;
	max_pos = 0;
	while (current)
	{
		if (current->index > max)
		{
			max = current->index;
			max_pos = pos;
		}
		pos++;
		current = current->next;
	}
	return (max_pos);
}

void	medium_sort(t_stack **a, t_stack **b)
{
	int	size;
	int	chunk_size;

	if (!a || !*a || !b || is_sorted(*a))
		return ;
	size = stack_size(*a);
	init_index(*a);
	assign_index(*a);
	if (size <= 100)
		chunk_size = size / 5;
	else
		chunk_size = 35;
	if (chunk_size < 1)
		chunk_size = 1;
	push_chunks(a, b, chunk_size);
	push_back_to_a(a, b);
}
