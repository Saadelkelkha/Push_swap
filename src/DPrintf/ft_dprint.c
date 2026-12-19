/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dprintf.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 11:45:31 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/11/05 11:45:33 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_dprintf.h"

void	ft_putchar(char c, int *count, int fd)
{
	write(fd, &c, 1);
	(*count)++;
}

void	ft_putnbr(long nb, int *count, int fd)
{
	long	n;
	char	*s;

	n = nb;
	s = "0123456789";
	if (n < 0)
	{
		write(fd, "-", 1);
		n = -n;
		(*count)++;
	}
	if (n >= 10)
	{
		ft_putnbr(n / 10, count, fd);
		n = n % 10;
	}
	(*count)++;
	write(fd, &s[n], 1);
}

void	ft_putstr(char *str, int *count, int fd)
{
	if (!str)
	{
		ft_putstr("(null)", count, fd);
		return ;
	}
	while (*str)
	{
		write(fd, str, 1);
		str++;
		(*count)++;
	}
}

void	ft_putnbrhex(unsigned long nb, char *s, int *count, int fd)
{
	if (nb >= 16)
	{
		ft_putnbrhex(nb / 16, s, count, fd);
		nb = nb % 16;
	}
	(*count)++;
	write(fd, &s[nb], 1);
}
