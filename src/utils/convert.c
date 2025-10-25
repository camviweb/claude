/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 00:26:40 by canguyen          #+#    #+#             */
/*   Updated: 2025/10/26 00:30:02 by canguyen         ###   ########.fr       */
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

int	ft_atoi(const char *str)
{
	int	i;
	int	nb;
	int	sign;

	i = 0;
	nb = 0;
	sign = 1;
	while ((str[i] > 8 && str[i] < 14) || str[i] == 32)
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] && str[i] >= '0' && str[i] <= '9')
	{
		nb = nb * 10 + (str[i] - '0');
		i++;
	}
	return (sign * nb);
}
