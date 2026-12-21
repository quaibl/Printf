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
		count += ft_putnbr_recursive(nb / 10);
	count += ft_putchar((nb % 10) + '0');
	return (count);
}

int	ft_putnbr(int n)
{
	long	nb;
	int		count;

	nb = n;
	count = 0;
	if (nb < 0)
	{
		ft_putchar('-');
		nb = -nb;
	}
	return (count + ft_putnbr_recursive(nb));
}
