/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 12:03:52 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/10/22 11:53:38 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static	int	ft_count_words(char const *s, char c)
{
	int	count;

	count = 0;
	while (*s)
	{
		if (*s != c && (*(s + 1) == c || *(s + 1) == '\0'))
			count++;
		s++;
	}
	return (count);
}

static void	*ft_free(char **arr, int i)
{
	while (i > 0)
		free(arr[--i]);
	free(arr);
	return (NULL);
}

static char	**fill_array(char const *s, char c, char **arr, int idx)
{
	int	i;

	i = 0;
	while (s[i] && !(s[i] == c))
		i++;
	if (i > 0)
	{
		arr[idx] = ft_substr(s, 0, i);
		if (!arr[idx])
			return (ft_free(arr, idx));
		while (s[i] && s[i] == c)
			i++;
		if (s[i])
			return (fill_array(s + i, c, arr, idx + 1));
		arr[idx + 1] = NULL;
	}
	else
		arr[idx] = NULL;
	return (arr);
}

char	**ft_split(char const *s, char c)
{
	char	**arr;
	char	*str;
	char	set[2];

	set[0] = c;
	set[1] = '\0';
	if (!s)
		return (NULL);
	str = ft_strtrim(s, set);
	if (!str)
		return (NULL);
	arr = malloc((ft_count_words(str, c) + 1) * sizeof(char *));
	if (!arr)
	{
		free(str);
		return (NULL);
	}
	if (!fill_array(str, c, arr, 0))
	{
		free(str);
		return (NULL);
	}
	free(str);
	return (arr);
}
