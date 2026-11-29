/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   numbers_list.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reabdall <reabdall@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 14:09:26 by reabdall          #+#    #+#             */
/*   Updated: 2026/11/29 14:23:09 by reabdall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    *in_lst(int num, t_stack** lst)
{
    t_stack *new;
    t_stack *last;

    last = lst;
    if (last)
    {
        while (last)
        {
            if (last->value == num)
            {
                clear_lst(lst);// or any equivelant function
                return (0);
            }
            last = last->next;
        }
    }
    new = new_lst(num);
    lst_add_back(new, lst);// or any equivelant function
    return(lst);
}

int	get_num(char **n)
{
	int	j;
	int	i;
    int s;
    int num;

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
			//remember to check for non numeric value and return error
			if (n[i][j] < '0' || n[i][j] > '9')
			{
				ft_printf("Error : non - numeric token in string %d \n", i);
				return (-1);
			}
			num = num * 10 + (n[i][j] - '0');
			j++;
		}
		// handle num
		ft_printf("%d \n ", s * num);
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
