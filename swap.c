/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   swap.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/30 15:44:59 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/11/30 20:39:59 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	swap(t_stack **swp)
{
	t_stack	*first;
	t_stack	*second;

	if (!*swp || !(*swp)->next)
		return (0);
	first = *swp;
	second = (*swp)->next;
	*swp = second;
	first->next = second->next;
	second->next = first;
	second->prev = NULL;
	first->prev = second;
	if (first->next)
		first->next->prev = first;
	return (1);
}

void	sa(t_stack **a, t_bench *bench)
{
	if (!swap(a))
		return ;
	if (bench)
    {
		bench->sa++;
		bench->total++;
    }
    else
        ft_printf("sa\n");
}

void	sb(t_stack **b, t_bench *bench)
{
	if (!swap(b))
		return ;
	if (bench)
    {
		bench->sb++;
		bench->total++;
    }
    else
		ft_printf("sb\n");
}

void	ss(t_stack **a, t_stack **b, t_bench *bench)
{
	if (!swap(a) && !swap(b))
		return ;
		
	if (bench)
    {
		bench->ss++;
		bench->total++;
    }
    else
		ft_printf("ss\n");
}
