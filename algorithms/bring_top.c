/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bring_top.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abharrat <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 18:43:29 by abharrat          #+#    #+#             */
/*   Updated: 2026/12/19 18:43:31 by abharrat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	bring_min_to_top(t_stack **a)
{
	int	pos;
	int	size;
	int	i;

	if (!a || !*a)
		return ;
	pos = find_min_position(*a);
	size = stack_size(*a);
	i = 0;
	if (pos <= size / 2)
		while (i++ < pos)
			ra(a);
	else
		while (i++ < size - pos)
			rra(a);
}

void	bring_max_to_top(t_stack **a)
{
	int	pos;
	int	size;
	int	i;

	if (!a || !*a)
		return ;
	pos = find_max_position(*a);
	size = stack_size(*a);
	i = 0;
	if (pos <= size / 2)
		while (i++ < pos)
			ra(a);
	else
		while (i++ < size - pos)
			rra(a);
}
