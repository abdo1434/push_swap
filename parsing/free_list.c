/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_list.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohilmi <sohilmi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 16:19:25 by sohilmi           #+#    #+#             */
/*   Updated: 2026/12/14 18:32:04 by sohilmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_list(t_stack *list)
{
	t_stack	*save;

	while (list)
	{
		save = list;
		list = list->next;
		free(save);
	}
}
