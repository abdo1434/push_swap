/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bring_max_index_to_top.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abharrat <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 18:43:22 by abharrat          #+#    #+#             */
/*   Updated: 2026/12/19 18:43:24 by abharrat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	bring_max_index_to_top(t_stack **b)
{
	int	pos;
	int	size;
	int	i;

	if (!b || !*b)
		return ;
	pos = find_max_index_position(*b);
	size = stack_size(*b);
	i = 0;
	if (pos <= size / 2)
		while (i++ < pos)
			rb(b);
	else
		while (i++ < size - pos)
			rrb(b);
}
