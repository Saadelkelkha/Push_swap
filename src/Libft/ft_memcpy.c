/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 11:14:09 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/10/19 09:56:29 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*ps;
	unsigned char	*pd;

	ps = (unsigned char *) src;
	pd = (unsigned char *) dest;
	i = 0;
	while (n > 0)
	{
		pd[i] = ps[i];
		i++;
		n--;
	}
	return (dest);
}
