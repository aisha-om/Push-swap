/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   adaptive.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/25 12:09:29 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/03 20:53:05 by  aabufarw       ###   ########.fr        */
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
	if (size <= 1 || disorder == 0.0f)
		return ;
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

void	sort_three(t_stack **a, t_bench *bench)
{
	int	first;
	int	second;
	int	third;

	if (!a || stack_size(*a) != 3)
		return ;
	first = (*a)->value;
	second = (*a)->next->value;
	third = (*a)->next->next->value;
	if (first > second && first > third)
		ra(a, bench);
	else if (second > first && second > third)
		rra(a, bench);
	if ((*a)->value > (*a)->next->value)
		sa(a, bench);
}
