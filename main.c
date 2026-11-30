/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   main.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/24 16:56:13 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/01 01:14:01 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	show_error_msg(void)
{
	write(2, "Error\n", 6);
}

char	*check_flag(char **argv, int *i, int *bench)
{
	char	*ch;
	int		is_flag;

	is_flag = argv[*i][1] == '-' && argv[*i][2] == '-';
	if (is_flag && ft_strcmp(argv[*i], "--bench"))
	{
		*bench = 1;
		(*i)++;
	}
	else
		ch = argv[*i];
	return (ch);
}

int	main(int argc, char *argv[])
{
	t_stack	*a;
	t_stack	*b;
	t_bench	count;

	a = NULL;
	b = NULL;
	int		i;
	int		bench;
	char	*type;

	i = 1;
	bench = 0;
	ft_bzero(&bench, sizeof(t_bench));
	if (argc > i)
	{
		type = check_flag(argv, &i, &bench);
		if (!type)
		{
			show_error_msg();
			return (-1);
		}
		if (argv[i] && get_nums((argv + i), &a) == -1)
		{
			ft_lstclear(&a);
			show_error_msg();
			return (-1);
		}
	}
	else
		return (0);
	adaptive_sort(&a, &b, &count, type);
	ft_lstclear(&a);
	return (0);
}
