/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abharrat <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 18:43:10 by abharrat          #+#    #+#             */
/*   Updated: 2026/12/19 18:43:14 by abharrat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	adaptive_sort(t_stack **a, t_stack **b)
{
	int	size;

	if (!a || !*a || !b || is_sorted(*a))
		return ;
	size = stack_size(*a);
	if (size <= 5)
		simple_sort(a, b);
	else if (size <= 100)
		medium_sort(a, b);
	else
		radix_sort(a, b);
}
