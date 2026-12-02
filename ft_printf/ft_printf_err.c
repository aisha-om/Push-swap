/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabufarw <aabufarw@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/27 22:38:57 by  aabufarw         #+#    #+#             */
/*   Updated: 2026/11/03 14:22:31 by aabufarw         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"


static void	ft_format_err(t_list *st, const char *ip)
{
	if (ip[st->i] == 'c')
		ft_putchar_fd(va_arg(st->ap, int), 2, &st->ret);
	else if (ip[st->i] == 's')
		ft_putstr_fd(va_arg(st->ap, char *), 2, &st->ret);
	else if (ip[st->i] == 'd' || ip[st->i] == 'i')
		ft_putnbr_fd(va_arg(st->ap, int), 2, &st->ret);
	else if (ip[st->i] == 'u')
		ft_putunbr_fd(va_arg(st->ap, unsigned int), 2, &st->ret);
	else if (ip[st->i] == 'X' || ip[st->i] == 'x')
		ft_puthex(va_arg(st->ap, unsigned int), ip[st->i], &st->ret);
	else if (ip[st->i] == 'p')
		ft_putptr(va_arg(st->ap, long long unsigned), &st->ret, 0);
}

static int	ft_handle_format_err(t_list *st, const char *ip)
{
	st->i++;
	if (ip[st->i] == '%')
		ft_putchar_fd('%', 2, &st->ret);
	else
		ft_format_err(st, ip);
	st->i++;
	return (0);
}

int	ft_printf_err(const char *ip, ...)
{
	t_list	st;
	int		tmp;

	st.i = 0;
	st.ret = 0;
	va_start(st.ap, ip);
	while (ip[st.i])
	{
		if (ip[st.i] == '%')
			ft_handle_format_err(&st, ip);
		else
			ft_putchar_fd(ip[st.i++], 2, &st.ret);
	}
	va_end(st.ap);
	tmp = st.ret;
	return (tmp);
}