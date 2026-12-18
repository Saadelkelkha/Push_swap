/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dprintf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 10:23:33 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/11/10 11:18:40 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_dprintf.h"

void	ft_putptr(void *ptr, int *count, int fd)
{
	unsigned long	c_ptr;

	c_ptr = (unsigned long) ptr;
	if (c_ptr == 0)
	{
		ft_putstr("(nil)", count, fd);
		return ;
	}
	ft_putstr("0x", count, fd);
	ft_putnbrhex(c_ptr, "0123456789abcdef", count, fd);
}

void	ft_check_print(const char format, va_list *ap, int *count, int fd)
{
	if (format == 'c')
		ft_putchar(va_arg(*ap, int), count, fd);
	else if (format == 's')
		ft_putstr(va_arg(*ap, char *), count, fd);
	else if (format == 'p')
		ft_putptr(va_arg(*ap, void *), count, fd);
	else if (format == 'd' || format == 'i')
		ft_putnbr(va_arg(*ap, int), count, fd);
	else if (format == 'u')
		ft_putnbr(va_arg(*ap, unsigned int), count, fd);
	else if (format == 'x')
		ft_putnbrhex(va_arg(*ap, unsigned int), "0123456789abcdef", count, fd);
	else if (format == 'X')
		ft_putnbrhex(va_arg(*ap, unsigned int), "0123456789ABCDEF", count, fd);
	else if (format == '%')
		ft_putchar('%', count, fd);
	else
	{
		ft_putchar('%', count, fd);
		ft_putchar(format, count, fd);
	}
}

int	ft_dprintf(int fd ,const char *format, ...)
{
	va_list	ap;
	int		count;

	if (!format)
		return (-1);
	count = 0;
	va_start(ap, format);
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			if (!*format)
			{
				va_end(ap);
				return (-1);
			}
			ft_check_print(*format, &ap, &count, fd);
		}
		else
			ft_putchar(*format, &count, fd);
		format++;
	}
	va_end(ap);
	return (count);
}
