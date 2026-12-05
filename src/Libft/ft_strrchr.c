/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 17:36:11 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/10/19 14:50:33 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

char	*ft_strrchr(const char *s, int c)
{
	char	*sc;
	char	*lo;

	sc = (char *)s;
	lo = 0;
	while (*sc)
	{
		if (*sc == (char)c)
			lo = sc;
		sc++;
	}
	if (*sc == (char)c)
		return (sc);
	return (lo);
}
