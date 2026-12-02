/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse-rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reabdall <reabdall@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:01:53 by reabdall          #+#    #+#             */
/*   Updated: 2026/12/02 15:57:21 by reabdall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void reverse_rotate(t_stack **r)
{
	t_stack	*first;
	t_stack	*last;
    t_stack	*temp;
    
    if (!r || !*r)
		return ;
    first = *r ;
    last = ft_lstlast(*r);
    if (last && first != last)
    {
        temp = last->prev;
        temp->next = NULL;
        first->prev = last;
        last->prev = NULL;
        last->next = first;
        *r = last;
    }
}
void    rra(t_stack **a, t_bench *bench)
{
    reverse_rotate(a);
    if (bench)
    {
        bench->rra++;
        bench->total++;
    }
    else
        ft_printf("rra\n");
}

void    rrb(t_stack **b, t_bench *bench)
{
    reverse_rotate(b);
    if (bench)
    {
        bench->rrb++;
        bench->total++;
    }
    else
        ft_printf("rrb\n");
}

void	rrr(t_stack **a, t_stack **b, t_bench *bench)
{
	reverse_rotate(a); 
    reverse_rotate(b);
    if (bench)
    {
        bench->rrr++;
        bench->total++;
    }
    else
        ft_printf("rrr\n");
}