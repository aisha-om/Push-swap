/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   main.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/24 16:56:13 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/03 17:16:26 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	show_error_msg(void)
{
	write(2, "Error\n", 6);
}

char	check_flag(char **argv, int *i, int *bench)
{
	char	ch;

	ch = 'a';
	if (ft_strcmp(argv[*i], "--bench") == 0)
	{
		*bench = 1;
		(*i)++;
	}
	if (argv[*i] && argv[*i][1] == '-' && argv[*i][0] == '-')
	{
		if (ft_strcmp(argv[*i], "--complex") == 0)
			ch = 'c';
		else if (ft_strcmp(argv[*i], "--medium") == 0)
			ch = 'm';
		else if (ft_strcmp(argv[*i], "--simple") == 0)
			ch = 's';
		else if (ft_strcmp(argv[*i], "--adaptive") == 0)
			ch = 'a';
		else
			ch = 0;
		(*i)++;
	}
	return (ch);
}
/* this function to test lst work*/

// void	print_nums(t_stack *lst)
// {
// 	while (lst)
// 	{
// 		ft_printf("%d (index: %d)\n", lst->value, lst->index);
// 		lst = lst->next;
// 	}
// }

int	main(int argc, char *argv[])
{
	int		i;
	int		is_bench;
	char	type;
	t_stack	*nums;

	i = 1;
	is_bench = 0;
	if (argc > i)
	{
		type = check_flag(argv, &i, &is_bench);
		if (!type)
		{
			show_error_msg();
			return (-1);
		}
		nums = NULL;
		if (argv[i] && get_nums(argv + i, &nums) == -1)
		{
			ft_lstclear(&nums);
			show_error_msg();
			return (-1);
		}
		dispatch(is_bench, type, &nums);
	}
	return (0);
}
