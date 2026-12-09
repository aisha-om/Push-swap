/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   quick_sort.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: reabdall <reabdall@student.42amman.com>   #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/06 19:09:26 by reabdall         #+#    #+#              */
/*   Updated: 2026/12/06 19:42:46 by reabdall        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// void	print_nums(t_stack *lst)
// {
// 	while (lst)
// 	{
// 		ft_printf("%d (index: %d)\n", lst->value, lst->index);
// 		lst = lst->next;
// 	}
// }

static int  pivot(int min, int max)
{
    return (min + (max - min + 1) / 4);
}

static int	find_max_pos(t_stack *b ,int index)
{
	int	pos;

	pos = 0;
	while (b)
	{
		if (b->index == index)
            return (pos);
		b = b->next;
		pos++;
	}
    return (-1);
}

static void	move_max_b_to_a(t_stack **a, t_stack **b, t_bench *bench)
{
	int	pos;
	int	size;

	if (!b || !*b)
		return ;
	size = stack_size(*b);
	pos = find_max_pos(*b, size - 1);
    if (pos == -1)
        return ;
	else if (pos <= size / 2)
	{
		while (pos-- > 0)
			rb(b, bench);
	}
	else
	{
		pos = size - pos;
		while (pos-- > 0)
			rrb(b, bench);
	}
	pa(a, b, bench);
}

static void	quick_sort(t_stack **a, t_bench *bench)
{
    t_stack *sec;
    t_stack *thi;

	if (!a || !*a || !(*a)->next || stack_sorted(*a))
		return ;
	sec = (*a)->next;
	if ((*a)->index > sec->index)
		sa(a, bench);
	sec = (*a)->next;
	if (sec->next != NULL && !stack_sorted(*a))
	{
		thi = sec->next;
		if (sec->index > thi->index )
		{
			ra(a, bench);
			sa(a, bench);
			rra(a, bench);
			quick_sort(a, bench);
		}
	}
}

static void psb(t_stack **a, t_stack **b, int *pushed, t_bench *bench)
{
	if (*b && (*a)->index < (*b)->index)
	{
		pb(a, b, bench);
		if ((*a)->index > (*a)->next->index)
			ss(a, b, bench);
		else
			sb(b, bench);
	}
	else
		pb(a, b, bench);
	(*pushed)--;
}
static void	partition_sort(t_stack **a, t_stack **b, int min, int max,
		t_bench *bench)
{
	int	p;
	int	pushed;
	int	size;

	size = stack_size(*a);
	if (size <= 3)
		return (quick_sort(a, bench));
	p = pivot(min, max);
	if (min >= max || p < 1)
		return ;
	pushed = p - min ;
	while (size-- > 0 && pushed > 0)
	{
		if ((*a)->index < p)
			psb(a, b, &pushed, bench);
		else
			ra(a, bench);
	}
	if (!stack_sorted(*a))
		partition_sort(a, b, p, max, bench);
}

static void	partition_b_to_a(t_stack **a, t_stack **b, int min, int max,
		t_bench *bench)
{
	int	size;

	if (!b || !*b || min >= max)
		return ;
	size = stack_size(*b);
	if (size <= 3)
	{
		while (*b)
			pa(a, b, bench);
		quick_sort(a, bench);
		return ;
	}
    while (size-- >= 3)
    {
        move_max_b_to_a(a, b, bench);
    }
	partition_b_to_a(a, b, min, size, bench);
}

void	complex_sort(t_stack **a, t_stack **b, t_bench *bench)
{
    int size;

    if (!a || !*a || !b || stack_sorted(*a))
		return ;
    size = stack_size(*a);

    if (!stack_sorted(*a))
        partition_sort(a, b, 0, size - 1, bench);
    if (*b)
        partition_b_to_a(a, b, 0, size - stack_size(*a) - 1 , bench);
}