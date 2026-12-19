/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_flags.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohilmi <sohilmi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:23:55 by sohilmi           #+#    #+#             */
/*   Updated: 2026/12/14 15:43:43 by sohilmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	check__notflags(char *s)
{
	int	not;

	not = 5;
	if (ft_strcmp("--simple", s))
		not--;
	if (ft_strcmp("--medium", s))
		not--;
	if (ft_strcmp("--complex", s))
		not--;
	if (ft_strcmp("--adaptive", s))
		not--;
	if (ft_strcmp("--bench", s))
		not--;
	if (not == 0)
		return (1);
	return (0);
}

int	get_flags(char *s, t_flags *flag)
{
	int	count;

	if (check__notflags(s))
		return (1);
	count = 0;
	if (!ft_strcmp("--simple", s))
		flag->simple += 1;
	if (!ft_strcmp("--medium", s))
		flag->medium += 1;
	if (!ft_strcmp("--complex", s))
		flag->complex += 1;
	if (!ft_strcmp("--adaptive", s))
		flag->adaptive += 1;
	if (!ft_strcmp("--bench", s))
		flag->bench += 1;
	count += (flag->simple + flag->medium);
	count += (flag->complex + flag->adaptive);
	if (count > 1 || flag->bench > 1)
		return (1);
	return (0);
}
