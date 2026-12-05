/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 08:54:56 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/10/21 10:04:36 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*conc;
	size_t	len_s1;
	size_t	len_s2;

	if (!s1 || !s2)
		return (NULL);
	len_s1 = ft_strlen(s1);
	len_s2 = ft_strlen(s2);
	conc = ft_calloc(len_s1 + len_s2 + 1, 1);
	if (!conc)
		return (NULL);
	ft_strlcat(conc, s1, len_s1 + 1);
	ft_strlcat(conc, s2, len_s1 + len_s2 + 1);
	return (conc);
}
