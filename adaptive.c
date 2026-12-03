/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   adaptive.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/25 12:09:29 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/03 23:15:03 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_indices(t_stack *a)
{
	t_stack	*cur;
	t_stack	*cmp;
	int		rank;

	cur = a;
	while (cur)
	{
		rank = 0;
		cmp = a;
		while (cmp)
		{
			if (cmp->value < cur->value)
				rank++;
			cmp = cmp->next;
		}
		cur->index = rank;
		cur = cur->next;
	}
}

void	adaptive_sort(t_stack **a, t_stack **b, t_bench *bench, float disorder)
{
	int	size;

	size = stack_size(*a);
	if (disorder < 0.2f)
	{
		if (bench)
			bench->algo = "Adaptive / O(n²)";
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

#include "push_swap.h"

void	sort_small(t_stack **a, t_stack **b, t_bench *bench)
{
	if (!a || !*a || !b)
		return ;
	if (stack_size(*a) <= 5)
		simple_sort(a, b, bench);
}
