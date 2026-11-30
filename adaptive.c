/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   adaptive.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/25 12:09:29 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/01 00:54:44 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_size(t_stack *stack)
{
	int		count;
	t_stack	*current;

	count = 0;
	current = stack;
	while (current)
	{
		count++;
		current = current->next;
	}
	return (count);
}

void	adaptive_sort(t_stack **a, t_stack **b, t_bench *bench, char *flag)
{
	int	size;

	size = stack_size(*a);
	if (flag)
		if (stack_sorted(*a))
		return ;
	if (flag && !ft_strcmp(flag, "--simple"))
		simple_sort(a, b, bench);
	else if (flag && !ft_strcmp(flag, "--medium"))
		medium_sort(a, b, size, bench);
	else if (flag && !ft_strcmp(flag, "--complex"))
		complex_sort(a, b, bench);
	else
	{
		bench->algo = "Adaptive / (O(n²))";
		bench->disorder = compute_disorder(a);
		if (size <= 1 || bench->disorder == 0.0f)
			return ;
		if (bench->disorder < 0.2f)
			simple_sort(a, b, bench);
		else if (bench->disorder < 0.5f)
			medium_sort(a, b, size, bench);
		else
			complex_sort(a, b, bench);
	}
}
