/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abharrat <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 18:42:49 by abharrat          #+#    #+#             */
/*   Updated: 2026/12/19 18:42:53 by abharrat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

# define __INTMAX INT_MAX
# define __INTMIN INT_MIN
# define __MAX 3000000000LL

typedef struct s_input
{
	char			*s;
	struct s_input	*next;
}t_input;

typedef struct s_flags
{
	int	simple;
	int	medium;
	int	complex;
	int	adaptive;
	int	bench;
}t_flags;

typedef struct s_stack
{
	int				data;
	int				index;
	struct s_stack	*next;
}t_stack;

/* Parsing */
t_stack	*parsing(char **argv, t_flags **flags);
t_input	*argv_to_list(char **argv);
t_stack	*create_node(int nbr);
ssize_t	super_atoi(const char *str);
void	free_list(t_stack *stack);
char	**ft_split(char const *s, char c);
int		get_flags(char *str, t_flags *flags);
int		ft_strcmp(char *s1, char *s2);
int		duplicate(t_stack *stack);

/* Stack utilities and indexing */
int		stack_size(t_stack *stack);
int		is_sorted(t_stack *stack);
void	init_index(t_stack *stack);
void	assign_index(t_stack *stack);
int		find_min_position(t_stack *stack);
int		find_max_position(t_stack *stack);
int		find_max_index_position(t_stack *stack);

/* Algorithms */
void	simple_sort(t_stack **a, t_stack **b);
void	medium_sort(t_stack **a, t_stack **b);
void	radix_sort(t_stack **a, t_stack **b);
void	adaptive_sort(t_stack **a, t_stack **b);
void	push_chunks(t_stack **a, t_stack **b, int chunk_size);
void	push_back_to_a(t_stack **a, t_stack **b);
void	bring_min_to_top(t_stack **a);
void	bring_max_to_top(t_stack **a);
void	bring_max_index_to_top(t_stack **b);

#endif
