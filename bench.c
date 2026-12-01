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

void	output(t_bench *bench)
{
	int	disorder_deci;
	int	disorder_int;

	disorder_deci = (int)(bench->disorder * 100);
	disorder_int = (int)(bench->disorder * 10000 - disorder_deci) % 10000;
	ft_printf("[bench] disorder:  %d.%d%%\n", disorder_int, disorder_int);
	ft_printf("[bench] strategy:  %s\n", bench->algo);
	ft_printf("[bench] total_ops:  %s\n", bench->total);
	ft_printf("[bench] sa:  %d  sb:  %d  ss:  %d  pa:  %d  pb:  %d\n",
                bench->sa, bench->sb, bench->ss, bench->pa, bench->pb);
    ft_printf("[bench] ra:  %d  rb:  %d  rr:  %d  rra:  %d  rrb:  %d  rrr:  %d\n",
                bench->ra, bench->rb, bench->rr, bench->rra, bench->rrb, bench->rrr);
}
