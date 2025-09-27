/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 11:06:32 by canguyen          #+#    #+#             */
/*   Updated: 2024/12/11 14:40:13 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*substr;
	size_t	i;

	i = 0;
	if (start >= (unsigned int)ft_strlen((char *)s))
		return (ft_strdup(""));
	substr = malloc(sizeof(char *) * (len + 1));
	if (!substr)
		return (NULL);
	while (s[start + i] && i < len)
	{
		substr[i] = s[start + i];
		i++;
	}
	substr[i] = '\0';
	return (substr);
}

int	ft_count_parts(char const *s, char c)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (s[i])
	{
		while (s[i] == c)
			i++;
		if (s[i] != '\0')
			count++;
		while (s[i] != c && s[i] != '\0')
			i++;
	}
	return (count);
}

int	get_lil_len(const char *s, char c)
{
	int	lil_len;

	lil_len = 0;
	while (*s != c && *s != '\0')
	{
		s++;
		lil_len++;
	}
	return (lil_len);
}

char	**ft_free(char **new)
{
	while (*new)
	{
		free(*new);
		new ++;
	}
	free(new);
	return (NULL);
}

char	**ft_split(char const *s, char c)
{
	char	**new;
	int		i;
	int		count;

	if (!s || !*s)
		return (NULL);
	new = malloc(sizeof(char *) * (ft_count_parts(s, c) + 1));
	if (!new)
		return (NULL);
	i = 0;
	count = ft_count_parts(s, c);
	while (i < count)
	{
		while (*s == c && *s != '\0')
			s++;
		new[i] = ft_substr(s, 0, get_lil_len(s, c));
		if (!new[i])
			return (ft_free(new));
		s += get_lil_len(s, c);
		i++;
	}
	new[i] = NULL;
	return (new);
}
