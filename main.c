/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reabdall <reabdall@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:56:13 by reabdall          #+#    #+#             */
/*   Updated: 2026/11/29 16:48:04 by reabdall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    show_error_msg()
{
    write(2,"Error\n",7);
}
/*
just for test
void	complex_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	b = a;
	bench->total =11;
    ft_printf("Complex\n");
}
void	medium_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	b = a;
	bench->total =75;
    ft_printf("m\n");
}
void	simple_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	b = a;
	bench->total =66;
    ft_printf("Simple\n");
}

void	adaptive_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	b = a;
	bench->total =66;
    ft_printf("adaptive\n");
}
*/

char check_flag(char **argv, int *i, int *bench)
{
    char    ch;
    int     is_flag;

    is_flag = argv[*i][1] == '-' && argv[*i][2] == '-';
    if (is_flag && ft_strcmp(argv[*i], "bench"))
    {
        bench = 1;
        (*i)++;
    }
    if (is_flag)
    {
        if (ft_strcmp(argv[*i], "--complex"))
            ch = 'c';
        else if (ft_strcmp(argv[*i], "--medium"))
            ch = 'm';
        else if (ft_strcmp(argv[*i], "--simple"))
            ch = 's';
        else if (ft_strcmp(argv[*i], "--adaptive"))
            ch = 'a';
        else
            ch = 0;
        (*i)++;    
    }
    return(ch);
}

int main(int argc, char *argv[])
{
    int     i;
    int     bench;
    char    type;
	char	**nums;

    i = 1;
    bench = 0;
    if (argc > i)
    {
        type = check_flag(argv, &i, &bench);
        if (!type)
        {
            show_error_msg();
            return (-1);
        }
        nums = NULL;
        if (argv[i] && get_nums(**(argv+i), nums) == -1)
        {
            ft_lstclear(nums);
            show_error_msg();
            return (-1);
        }
    }
    
    return (0);
}