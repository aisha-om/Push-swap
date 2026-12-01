/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch-v2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reabdall <reabdall@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:30:00 by reabdall          #+#    #+#             */
/*   Updated: 2026/12/01 16:39:44 by reabdall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static const char	*get_algo_name(char type)
{
	if (type == 'c')
		return ("Complex / O(n log n)");
	if (type == 'm')
		return ("Medium / O(n sqrt(n))");
	if (type == 's')
		return ("Simple / O(n^2)");
	return ("Adaptive");
}

void	dispatch(int use_bench, char type, t_stack **nums)
{
	t_stack	*b;
	t_bench	bench;
	t_bench	*bench_ptr;

	b = NULL;
	ft_bzero(&bench, sizeof(t_bench));
	bench.algo = (char *) get_algo_name(type);
	if (use_bench)
		bench_ptr = &bench;
	else
		bench_ptr = NULL;
	if (type == 'a')
		adaptive_sort(nums, &b, bench_ptr);
	else if (type == 'c')
		complex_sort(nums, &b, bench_ptr);
	else if (type == 'm')
		medium_sort(nums, &b, stack_size(*nums), bench_ptr);
	else if (type == 's')
		simple_sort(nums, &b, bench_ptr);
	if (use_bench)
		output(&bench);
	ft_lstclear(&b);
	ft_lstclear(nums);
}
