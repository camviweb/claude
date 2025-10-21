/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 19:54:45 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/21 21:45:23 by canguyen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static int	count_digits(int n)
{
	int		len;
	long	nbr;

	len = 1;
	nbr = n;
	if (n < 0)
	{
		len++;
		nbr = -nbr;
	}
	while (nbr >= 10)
	{
		nbr /= 10;
		len++;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	char	*new;
	int		i;
	long	nbr;

	i = count_digits(n);
	new = malloc(sizeof(char) * (i + 1));
	if (!new)
		return (NULL);
	nbr = n;
	if (n < 0)
	{
		new[0] = '-';
		nbr = -nbr;
	}
	new[i--] = '\0';
	while (nbr >= 10)
	{
		new[i--] = nbr % 10 + '0';
		nbr /= 10;
	}
	new[i] = nbr + '0';
	return (new);
}

