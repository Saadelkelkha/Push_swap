/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 10:23:33 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/11/10 11:18:40 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_putptr(void *ptr, int *count)
{
	unsigned long	c_ptr;

	c_ptr = (unsigned long) ptr;
	if (c_ptr == 0)
	{
		ft_putstr("(nil)", count);
		return ;
	}
	ft_putstr("0x", count);
	ft_putnbrhex(c_ptr, "0123456789abcdef", count);
}

void	ft_check_print(const char format, va_list *ap, int *count)
{
	if (format == 'c')
		ft_putchar(va_arg(*ap, int), count);
	else if (format == 's')
		ft_putstr(va_arg(*ap, char *), count);
	else if (format == 'p')
		ft_putptr(va_arg(*ap, void *), count);
	else if (format == 'd' || format == 'i')
		ft_putnbr(va_arg(*ap, int), count);
	else if (format == 'u')
		ft_putnbr(va_arg(*ap, unsigned int), count);
	else if (format == 'x')
		ft_putnbrhex(va_arg(*ap, unsigned int), "0123456789abcdef", count);
	else if (format == 'X')
		ft_putnbrhex(va_arg(*ap, unsigned int), "0123456789ABCDEF", count);
	else if (format == '%')
		ft_putchar('%', count);
	else
	{
		ft_putchar('%', count);
		ft_putchar(format, count);
	}
}

int	ft_printf(const char *format, ...)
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
			ft_check_print(*format, &ap, &count);
		}
		else
			ft_putchar(*format, &count);
		format++;
	}
	va_end(ap);
	return (count);
}
