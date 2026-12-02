/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   rotate.c                                          :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/30 16:54:35 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/11/30 17:32:29 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	rotate(t_stack **rot)
{
	t_stack	*first;
	t_stack	*last;

	if (!*rot || !(*rot)->next)
		return (0);
	first = *rot;
	last = *rot;
	while (last->next)
		last = last->next;
	*rot = first->next;
	(*rot)->prev = NULL;
	first->next = NULL;
	last->next = first;
	first->prev = last;
	return (1);
}

void	ra(t_stack **a, t_bench *bench)
{
	if (!rotate(a))
		return ;
	 if (bench)
    {
		bench->ra++;
		bench->total++;
    }
    else
        ft_printf("ra\n");
}

void	rb(t_stack **b, t_bench *bench)
{
	if (!rotate(b))
		return ;
	if (bench)
    {
		bench->rb++;
		bench->total++;
    }
    else
        ft_printf("rb\n");
}

void	rr(t_stack **a, t_stack **b, t_bench *bench)
{
	if (!rotate(a) && !rotate(b))
		return ;
	if (bench)
    {
		bench->rr++;
		bench->total++;
    }
    else
        ft_printf("rr\n");
}
