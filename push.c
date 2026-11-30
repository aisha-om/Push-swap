/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   push.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/30 15:34:39 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/11/30 15:36:56 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push(t_stack **src, t_stack **dst)
{
	t_stack	*tmp;

	if (!*src)
		return ;
	tmp = *src;
	*src = (*src)->next;
	if (*src)
		(*src)->prev = NULL;
	tmp->next = *dst;
	if (*dst)
		(*dst)->prev = tmp;
	*dst = tmp;
}

void	pa(t_stack **a, t_stack **b, t_bench *bench)
{
	push(b, a);
	if (bench)
	{
		bench->pa++;
		bench->total++;
	}
	else
		write(1, "pa\n", 3);
}

void	pb(t_stack **a, t_stack **b, t_bench *bench)
{
	push(a, b);
	if (bench)
	{
		bench->pb++;
		bench->total++;
	}
	else
	write(1, "pb\n", 3);
}
