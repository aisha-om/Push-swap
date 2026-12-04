/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   numbers_list.c                                    :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: reabdall <reabdall@student.42amman.com>   #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/29 14:09:26 by reabdall         #+#    #+#              */
/*   Updated: 2026/12/05 00:28:56 by reabdall        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	contain_num(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] >= '0' && str[i] <= '9')
			return (1);
		i++;
	}
	return (0);
}

void	*in_lst(int num, t_stack **lst)
{
	t_stack	*new;
	t_stack	*last;

	last = *lst;
	if (last)
	{
		while (last->next)
		{
			if (last->value == num)
				return (NULL);
			last = last->next;
		}
		if (last->value == num)
			return (NULL);
	}
	new = ft_new_lst(num, 0);
	new->prev = last;
	if (last)
		last->next = new;
	else
		*lst = new;
	return (lst);
}

static int	parse_num(char *arg, int *j, long *num)
{
	int	s;

	s = 1;
	if (arg[*j] == '-' || arg[*j] == '+')
	{
		if (arg[*j] == '-')
			s = -1;
		(*j)++;
	}
	while (arg[*j] && arg[*j] != ' ')
	{
		if (arg[*j] < '0' || arg[*j] > '9' || *num > 2147483648)
			return (-1);
		*num = *num * 10 + (arg[*j] - '0');
		(*j)++;
	}
	*num *= s;
	if (*num > 2147483647 || *num < -2147483648)
		return (-1);
	return (0);
}

int	get_nums(char **n, t_stack **lst)
{
	int		j;
	int		i;
	long	num;

	i = 0;
	j = 0;
	while (n[i])
	{
		num = 0;
		if (!contain_num(n[i]) && j == 0)
			return (-1);
		while (n[i][j] == ' ')
			j++;
		if (parse_num(n[i], &j, &num) == -1 || !in_lst(num, lst))
			return (-1);
		while (n[i][j] == ' ')
			j++;
		if (n[i][j] == '\0')
		{
			i++;
			j = 0;
		}
	}
	return (0);
}
