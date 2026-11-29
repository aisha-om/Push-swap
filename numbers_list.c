/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   numbers_list.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reabdall <reabdall@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 14:09:26 by reabdall          #+#    #+#             */
/*   Updated: 2026/11/29 14:50:18 by reabdall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    *in_lst(int num, t_stack** lst)
{
    t_stack *new;
    t_stack *last;
    int     index;

    last = lst;
    index = 1;
    if (last)
    {
        while (last)
        {
            if (last->value == num)
            {
                clear_lst(lst);// or any equivelant function
                return (NULL);
            }
            last = last->next;
        }
        index = last->index + 1;
    }
    new = new_lst(num, index);
    last->next = new;//check for NULL
    new->prev = last;
    return(lst);
}

int	get_nums(char **n, t_stack** lst)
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
			if (n[i][j] < '0' || n[i][j] > '9')
				return (-1);
			num = num * 10 + (n[i][j] - '0');
			j++;
		}
		// handle num
		if(! in_lst(s * num, lst))
            return(-1);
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
