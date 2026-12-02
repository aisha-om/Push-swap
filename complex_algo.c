/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_algo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reabdall <reabdall@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 17:09:35 by  aabufarw         #+#    #+#             */
/*   Updated: 2026/12/02 14:12:58 by reabdall         ###   ########.fr       */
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

static void	sort_bit(t_stack **a, t_stack **b, int bit, int size, t_bench *bench)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if (((*a)->index >> bit) & 1)
		{
			// ra
		}
		else
		{
			// pb
		}
		i++;
	}
	while (*b)
		pa(a, b, bench);
}

void	complex_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	int	size;
	int	bits;
	int	i;

	size = stack_size(*a);
	if (size <= 1)
		return ;
	bits = get_max_bits(size);
	i = 0;
	while (i < bits)
	{
		sort_bit(a, b, i, size, bench);
		i++;
	}
}
