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

void	adaptive_sort(t_stack **a, t_stack **b, t_bench *bench, float disorder)
{
	int		size;

	size = stack_size(*a);
	if (size <= 1 || disorder == 0.0f)
		return ;
	if (disorder < 0.2f)
	{
		simple_sort(a, b, bench);
	}
	else if (disorder < 0.5f)
	{
		if (bench)
			bench->algo = "Adaptive / O(n√n)";
		medium_sort(a, b, size, bench);
	}
	else
	{
		if (bench)
			bench->algo = "Adaptive / O(nlogn)";
		complex_sort(a, b, bench);
	}
}
