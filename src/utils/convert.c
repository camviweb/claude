/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: canguyen <canguyen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 00:26:40 by canguyen          #+#    #+#             */
/*   Updated: 2025/11/01 20:14:29 by canguyen         ###   ########.fr       */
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

int	is_overflow(const char *str)
{
	int					i;
	unsigned long long	nb;
	unsigned long long	limit;

	i = 0;
	nb = 0;
	limit = 9223372036854775807ULL;
	while ((str[i] > 8 && str[i] < 14) || str[i] == 32)
		i++;
	if (str[i] == '+')
		i++;
	else if (str[i] == '-')
	{
		limit = 9223372036854775808ULL;
		i++;
	}
	while (str[i] && str[i] >= '0' && str[i] <= '9')
	{
		if (nb > (limit - (str[i] - '0')) / 10)
			return (GENERAL_ERR);
		nb = nb * 10 + (str[i] - '0');
		i++;
	}
	return (SUCCESS);
}

long long	ft_atoll(const char *str)
{
	int					i;
	unsigned long long	nb;
	int					sign;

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
