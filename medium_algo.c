/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   medium_algo.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/25 16:45:58 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/03 23:02:35 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	chunk_size(int n)
{
	int	size;

	size = 1;
	while (size <= (n - 1) / size)
		size++;
	return (size);
}

static void push_chunk(t_stack * *a, t_stack * *b,
	int	high, t_bench *bench)
{
	int	low;
	int	mid;
	int	count;

	low = stack_size(*b);
	mid = low + (high - low) / 2;
	count = high - low;
	while (*a && count > 0)
	{
		if ((*a)->index < high)
		{
			pb(a, b, bench);
			if ((*b)->index < mid && (*b)->next)
				rb(b, bench);
			count--;
		}
		else
			ra(a, bench);
	}
}

static int	find_position(t_stack *stack, int index)
{
	int	pos;

	pos = 0;
	while (stack)
	{
		if (stack->index == index)
			return (pos);
		stack = stack->next;
		pos++;
	}
	return (-1);
}

static void move_to_top(t_stack * *b, int pos,
	int	len, t_bench *bench)
{
	if (pos <= len / 2)
	{
		while (pos > 0)
		{
			rb(b, bench);
			pos--;
		}
	}
	else
	{
		while (pos < len)
		{
			rrb(b, bench);
			pos++;
		}
	}
}

void	medium_sort(t_stack **a, t_stack **b, int n, t_bench *bench)
{
	int	size;
	int	high;

	if (!a || !*a || !b || n < 2 || stack_sorted(*a))
		return ;
	if (n <= 5)
	{
		sort_small(a, b, bench);
		return ;
	}
	size = chunk_size(n);
	high = size;
	while (*a)
	{
		if (high > n)
			high = n;
		push_chunk(a, b, high, bench);
		high += size;
	}
	while (n > 0)
	{
		move_to_top(b, find_position(*b, n - 1), n, bench);
		pa(a, b, bench);
		n--;
	}
}
