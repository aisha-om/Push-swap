/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   numbers_list.c                                    :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/29 14:09:26 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/01 00:53:07 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	*in_lst(int num, t_stack **lst)
{
	t_stack	*new;
	t_stack	*last;
	int		index;

	last = *lst;
	index = 0;
	while (last)
	{
		if (last->value == num)
			return (NULL);
		index = last->index + 1;
		last = last->next;
	}
	new = ft_new_lst(num, index);
	if (!new)
		return (NULL);
	if (!last)
		*lst = new;
	else
	{
		last->next = new;
		new->prev = last;
	}
	return (new);
}

int	get_nums(char **n, t_stack **lst)
{
	int	j;
	int	i;
	int	s;
	int	num;

	i = 0;
	while (n[i])
	{
		num = 0;
		if (n[i][j] == '-')
		{
			j++;
			s = -1;
		}
		while (n[i][j] && n[i][j] != ' ')
		{
			if (n[i][j] < '0' || n[i][j] > '9')
				return (-1);
			num = num * 10 + (n[i][j] - '0');
			j++;
		}
		if (!in_lst(s * num, lst))
			return (-1);
		if (n[i][j] == ' ')
			j++;
		else if (n[i][j] == '\0')
		{
			i++;
			j = 0;
		}
		s = 1;
	}
	return (0);
}
