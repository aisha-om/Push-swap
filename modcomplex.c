/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   modcomplex.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/05 21:54:01 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/05 21:59:42 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bits(int size)
{
	int	max;
	int	bits;

	max = size - 1;
	bits = 0;
	while (max > 0)
	{
		max >>= 1;
		bits++;
	}
	return (bits);
}

static void	radix_a(t_stack **a, t_stack **b, int bit, t_bench *bench)
{
	int	size;

	size = stack_size(*a);
	while (size > 0)
	{
		if ((((*a)->index >> bit) & 1) == 0)
			pb(a, b, bench);
		else
			ra(a, bench);
		size--;
	}
}

static void	radix_b(t_stack **a, t_stack **b, int bit, t_bench *bench)
{
	int	size;

	size = stack_size(*b);
	while (size > 0)
	{
		if ((((*b)->index >> bit) & 1) == 1)
			pa(a, b, bench);
		else
			rb(b, bench);
		size--;
	}
}

void	complex_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	int	bit;
	int	size;
	int	max_bits;

	if (!a || !*a || !b || stack_sorted(*a))
		return ;
	size = stack_size(*a);
	if (size <= 5)
	{
		sort_small(a, b, bench);
		return ;
	}
	max_bits = get_max_bits(size);
	bit = 0;
	while (bit < max_bits)
	{
		radix_b(a, b, bit, bench);
		radix_a(a, b, bit, bench);
		bit++;
	}
	while (*b)
		pa(a, b, bench);
}
