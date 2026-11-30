/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 16:07:59 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/10/21 14:06:41 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static	char	*ft_convert_nbr(int n, char *str, int is_nega, int count)
{
	long	nbr;
	int		i;

	nbr = n;
	i = 0;
	str[count] = '\0';
	if (n == 0)
		str[0] = '0';
	if (is_nega == 1)
	{
		nbr = -nbr;
		str[i] = '-';
	}
	i++;
	while (nbr > 0)
	{
		str[count - i] = (nbr % 10) + '0';
		nbr /= 10;
		i++;
	}
	return (str);
}

char	*ft_itoa(int n)
{
	long	nbr;
	char	*str;
	int		count;
	int		is_nega;

	nbr = n;
	count = 0;
	is_nega = 0;
	if (nbr < 0)
	{
		nbr = -nbr;
		is_nega = 1;
		count++;
	}
	while (nbr >= 10)
	{
		count++;
		nbr /= 10;
	}
	count++;
	str = malloc(sizeof(char) * (count + 1));
	if (!str)
		return (NULL);
	return (ft_convert_nbr(n, str, is_nega, count));
}
