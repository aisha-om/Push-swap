/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   simple_algo.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/23 21:24:21 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/03 23:01:48 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_stack **a, t_bench *bench)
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

static t_stack	*find_min(t_stack *a)
{
	t_stack	*min;

	if (!a)
		return (NULL);
	min = a;
	a = a->next;
	while (a)
	{
		if (a->value < min->value)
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
			rra(a, bench);
	}
}

void	simple_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	t_stack	*min;
	int		size;

	if (!a || !*a || !b || stack_sorted(*a))
		return ;
	size = stack_size(*a);
	if (size == 2)
	{
		sa(a, bench);
		return ;
	}
	while (size > 3)
	{
		min = find_min(*a);
		move_min(a, min_position(*a, min), bench);
		pb(a, b, bench);
		size--;
	}
	sort_three(a, bench);
	while (*b)
		pa(a, b, bench);
}
