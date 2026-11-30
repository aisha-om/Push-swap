/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   simple_algo.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/23 21:24:21 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/01 00:36:25 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_stack	*find_min(t_stack *a)
{
	t_stack	*min;

	if (!a)
		return (NULL);
	min = a;
	while (a)
	{
		if (a->index < min->index)
			min = a;
		a = a->next;
	}
	return (min);
}

static int	min_position(t_stack *a, t_stack *min)
{
	int	pos;

	pos = 0;
	while (a && a != min)
	{
		pos++;
		a = a->next;
	}
	return (pos);
}

static void	move_min(t_stack **a, int pos, t_bench *bench)
{
	int	size;
	int	moves;

	size = stack_size(*a);
	if (pos <= size / 2)
	{
		while (pos-- > 0)
			ra(a, bench);
	}
	else
	{
		moves = size - pos;
		while (moves-- > 0)
			//rra(a, bench);
		;
	}
}

void	simple_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	t_stack	*min;
	int		size;

	bench->algo = "Adaptive / (O(n²))";
	if (!a || !*a || !b)
		return ;
	size = stack_size(*a);
	if (size <= 1 || stack_sorted(*a))
		return ;
	while (stack_size(*a) > 2)
	{
		min = find_min(*a);
		move_min(a, min_position(*a, min), bench);
		pb(a, b, bench);
	}
	if ((*a)->next && (*a)->index > (*a)->next->index)
		sa(a, bench);
	while (*b)
		pa(a, b, bench);
}
