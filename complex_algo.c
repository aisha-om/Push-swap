/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_algo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By:  aabufarw <aabufarw@student.42.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 17:09:35 by  aabufarw         #+#    #+#             */
/*   Updated: 2026/12/03 21:06:22 by  aabufarw        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bits(t_stack *a)
{
	int	max;
	int	max_bits;

	max = 0;
	while (a)
	{
		if (a->index > max)
			max = a->index;
		a = a->next;
	}
	max_bits = 0;
	while ((max >> max_bits) != 0)
		max_bits++;
	return (max_bits);
}

void	complex_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	int	i;
	int	j;
	int	size;
	int	max_bits;

	if (!a || !*a || !(*a)->next)
		return ;
	size = stack_size(*a);
	max_bits = get_max_bits(*a);
	i = 0;
	while (i < max_bits)
	{
		j = 0;
		while (j < size)
		{
			if ((((*a)->index >> i) & 1) == 0)
				pb(a, b, bench);
			else
				ra(a, bench);
			j++;
		}
		while (*b)
			pa(a, b, bench);
		i++;
	}
}
