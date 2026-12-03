/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   bench.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By:  aabufarw <aabufarw@student.42.fr>        #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/29 16:31:24 by  aabufarw        #+#    #+#              */
/*   Updated: 2026/12/03 22:44:29 by  aabufarw       ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	output(t_bench *bench)
{
	int	fraction;
	int	whole;

	whole = (int)(bench->disorder * 10000.0 + 0.5);
	fraction = whole % 100;
	whole = whole / 100;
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
