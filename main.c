#include "push_swap.h"

static void	run_algorithm(t_stack **a, t_stack **b, t_flags *flags)
{
	if (flags->simple)
		simple_sort(a, b);
	else if (flags->medium)
		medium_sort(a, b);
	else if (flags->adaptive)
		adaptive_sort(a, b);
	else
		radix_sort(a, b);
}

int	main(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;
	t_flags	*flags;

	if (argc < 2)
		return (0);
	a = parsing(argv + 1, &flags);
	if (!a)
		return (write(2, "Error\n", 6), 1);
	if (duplicate(a))
		return (free_list(a), free(flags), write(2, "Error\n", 6), 1);
	b = NULL;
	if (!is_sorted(a))
		run_algorithm(&a, &b, flags);
	free_list(a);
	free_list(b);
	free(flags);
	return (0);
}
