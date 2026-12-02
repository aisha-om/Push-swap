/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reabdall <reabdall@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:31:24 by reabdall          #+#    #+#             */
/*   Updated: 2026/11/30 15:12:50 by reabdall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
// void	ft_printf_err(char *str)
// {
// 	while (*str)
// 	{
// 		write(2, str, 1);
// 		*str++;
// 	}
// }

void	output(t_bench *bench)
{
	int	fraction;
	int	whole;

	fraction = (int)(bench->disorder * 10000) % 100;
	whole = (int)(bench->disorder * 100);
	if (fraction < 10)
		ft_printf_err("[bench] disorder:  %d.0%d%%\n", whole, fraction);
	else
		ft_printf_err("[bench] disorder:  %d.%d%%\n", whole, fraction);
	ft_printf_err("[bench] strategy:  %s\n", bench->algo);
	ft_printf_err("[bench] total_ops:  %d\n", bench->total);
	ft_printf_err("[bench] sa:  %d  sb:  %d  ss:  %d  pa:  %d  pb:  %d\n",
                bench->sa, bench->sb, bench->ss, bench->pa, bench->pb);
    ft_printf_err("[bench] ra:  %d  rb:  %d  rr:  %d  rra:  %d  rrb:  %d  rrr:  %d\n",
                bench->ra, bench->rb, bench->rr, bench->rra, bench->rrb, bench->rrr);
}
