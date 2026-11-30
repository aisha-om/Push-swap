/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reabdall <reabdall@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 12:35:14 by  aabufarw         #+#    #+#             */
/*   Updated: 2026/11/30 15:59:17 by reabdall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include"push_swap.h"

// static t_stack	*ft_lstlast(t_stack *lst)
// {
// 	if (!lst)
// 		return (NULL);
// 	while (lst->next)
// 		lst = lst->next;
// 	return (lst);
// }

t_stack	*ft_new_lst(int value, int i)
{
	t_stack	*new;

	new = (t_stack *) malloc(sizeof(t_stack));
	if (!new)
		return (NULL);
	new->value = value;
	new->index = i;
	new->prev = NULL;
	new->next = NULL;
	return (new);
}

void	ft_lstclear(t_stack **lst)
{
	t_stack	*current;
	t_stack	*next;

	if (!lst || !(*lst))
		return ;
	current = *lst;
	while (current)
	{
		next = current->next;
		current->value = 0;
		current->index = 0;
		free(current);
		current = next;
	}
	*lst = NULL;
}

int	stack_sorted(t_stack *stack)
{
	if (!stack)
		return (1);
	while (stack->next)
	{
		if (stack->value < stack->next->value)
			stack = stack->next;
		else
			return (0);
	}
	return (1);
}
