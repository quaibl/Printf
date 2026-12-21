/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_numbers.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mquaibl <mquaibl@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-19 15:34:30 by mquaibl           #+#    #+#             */
/*   Updated: 2026-12-19 15:34:30 by mquaibl          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

static int	ft_putnbr_recursive(long nb)
{
	int	count;

	count = 0;
	if (nb >= 10)
	{
		count = ft_putnbr_recursive(nb / 10);
		if (count == -1)
			return (-1);
	}
	if (ft_putchar((nb % 10) + '0') == -1)
		return (-1);
	return (count + 1);
}

int	ft_putnbr(int n)
{
	long	nb;
	int		count;
	int		res;

	nb = n;
	count = 0;
	if (nb < 0)
	{
		count = ft_putchar('-');
		if (count == -1)
			return (-1);
		nb = -nb;
	}
	res = ft_putnbr_recursive(nb);
	if (res == -1)
		return (-1);
	return (count + res);
}
