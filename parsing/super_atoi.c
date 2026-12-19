#include "push_swap.h"

ssize_t	super_atoi(const char *str)
{
	ssize_t	result;
	int		sign;
	int		i;

	result = 0;
	sign = 1;
	i = 0;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!str[i])
		return (__MAX);
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + str[i] - '0';
		if (sign == 1 && result > INT_MAX)
			return (__MAX);
		if (sign == -1 && result > (ssize_t)INT_MAX + 1)
			return (__MAX);
		i++;
	}
	if (str[i])
		return (__MAX);
	return (result * sign);
}
