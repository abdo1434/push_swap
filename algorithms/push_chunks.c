/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_chunks.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abharrat <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 18:44:23 by abharrat          #+#    #+#             */
/*   Updated: 2026/12/19 18:44:25 by abharrat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_chunks(t_stack **a, t_stack **b, int chunk_size)
{
	int	pushed;
	int	size;

	if (!a || !*a || !b || chunk_size < 1)
		return ;
	size = stack_size(*a);
	pushed = 0;
	while (pushed < size)
	{
		if ((*a)->index <= pushed)
		{
			pb(a, b);
			rb(b);
			pushed++;
		}
		else if ((*a)->index < pushed + chunk_size)
		{
			pb(a, b);
			pushed++;
		}
		else
			ra(a);
	}
}
