/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_algo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By:  aabufarw <aabufarw@student.42.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 17:09:35 by  aabufarw         #+#    #+#             */
/*   Updated: 2026/12/02 14:45:40 by  aabufarw        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static unsigned int	get_key(int value)
{
	return ((unsigned int) value ^ (1U << 31));
}

static int	get_max_bits(t_stack *a)
{
	unsigned int	max;
	unsigned int	key;
	int				bits;

	max = 0;
	bits = 0;
	while (a)
	{
		key = get_key(a->value);
		if (key > max)
			max = key;
		a = a->next;
	}
	while (max > 0)
	{
		max >>= 1;
		bits++;
	}
	return (bits);
}

static void sort_bit(t_stack * *a, t_stack * *b,
	int	bit, t_bench *bench)
{
	int	i;
	int	size;

	i = 0;
	size = stack_size(*a);
	while (i < size)
	{
		if ((get_key((*a)->value) >> bit) & 1U)
			ra(a, bench);
		else
			pb(a, b, bench);
		i++;
	}
	while (*b)
		pa(a, b, bench);
}

void	complex_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	int	bits;
	int	i;

	if (stack_sorted(*a))
		return ;
	bits = get_max_bits(*a);
	i = 0;
	while (i < bits && !stack_sorted(*a))
	{
		sort_bit(a, b, i, bench);
		i++;
	}
}
