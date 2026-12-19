/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   duplicate.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohilmi <sohilmi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:43:32 by sohilmi           #+#    #+#             */
/*   Updated: 2026/12/14 18:29:00 by sohilmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	duplicate(t_stack *list)
{
	t_stack	*save;

	while (list)
	{
		save = list->next;
		while (save)
		{
			if (list->data == save->data)
				return (1);
			save = save->next;
		}
		list = list->next;
	}
	return (0);
}
