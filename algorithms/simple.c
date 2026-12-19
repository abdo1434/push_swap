/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abharrat <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 18:45:34 by abharrat          #+#    #+#             */
/*   Updated: 2026/12/19 18:45:36 by abharrat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_min_position(t_stack *stack)
{
	int		min;
	int		pos;
	int		min_pos;
	t_stack	*current;

	if (!stack)
		return (-1);
	min = stack->data;
	pos = 0;
	min_pos = 0;
	current = stack;
	while (current)
	{
		if (current->data < min)
		{
			min = current->data;
			min_pos = pos;
		}
		pos++;
		current = current->next;
	}
	return (min_pos);
}

int	find_max_position(t_stack *stack)
{
	int		max;
	int		pos;
	int		max_pos;
	t_stack	*current;

	if (!stack)
		return (-1);
	max = stack->data;
	pos = 0;
	max_pos = 0;
	current = stack;
	while (current)
	{
		if (current->data > max)
		{
			max = current->data;
			max_pos = pos;
		}
		pos++;
		current = current->next;
	}
	return (max_pos);
}

int	stack_size(t_stack *stack)
{
	int	count;

	count = 0;
	while (stack)
	{
		count++;
		stack = stack->next;
	}
	return (count);
}

void	simple_sort(t_stack **a, t_stack **b)
{
	if (!a || !b)
		return ;
	while (*a)
	{
		bring_max_to_top(a);
		pb(a, b);
	}
	while (*b)
		pa(a, b);
}
