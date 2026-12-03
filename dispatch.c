/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   dispatch.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/01 14:07:00 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/03 20:51:04 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
/* those are suggestion in how to dispatch algoes it use the old adaptive */

static void	dispatch_terminal(char type, t_stack **a, t_stack **b)
{
	if (type == 'a')
		adaptive_sort(a, b, NULL, compute_disorder(a));
	else if (type == 'c')
		complex_sort(a, b, NULL);
	else if (type == 'm')
		medium_sort(a, b, stack_size(*a), NULL);
	else if (type == 's')
		simple_sort(a, b, NULL);
}

static void	dispatch_bench(char type, t_stack **a, t_stack **b)
{
	t_bench	bench;

	ft_bzero(&bench, sizeof(t_bench));
	bench.disorder = compute_disorder(a);
	if (type == 'a')
	{
		bench.algo = "Adaptive / (O(n²))";
		adaptive_sort(a, b, &bench, bench.disorder);
	}
	else if (type == 'c')
	{
		bench.algo = "Complex / O(n log n)";
		complex_sort(a, b, &bench);
	}
	else if (type == 'm')
	{
		bench.algo = "Medium / O(n√n) )";
		medium_sort(a, b, stack_size(*a), &bench);
	}
	else if (type == 's')
	{
		bench.algo = "Simple / O(n²)";
		simple_sort(a, b, &bench);
	}
	output(&bench);
}

void	dispatch(int bench, char type, t_stack **nums)
{
	t_stack	*b;
	size_t	size;

	b = NULL;
	assign_indices(*nums);
	size = stack_size(*nums);
	if (size <= 1 || stack_sorted(*nums) == 1 || !nums || !*nums)
		return ;
	if (bench)
		dispatch_bench(type, nums, &b);
	else
		dispatch_terminal(type, nums, &b);
	ft_lstclear(nums);
	ft_lstclear(&b);
}
