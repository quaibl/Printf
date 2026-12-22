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

int	ft_putnbr_base(uintmax_t n, const char *base, unsigned int radix)
{
	int	count;

	count = 0;
	if (n >= radix)
	{
		count = ft_putnbr_base(n / radix, base, radix);
		if (count < 0)
			return (-1);
	}
	if (ft_putchar(base[n % radix]) < 0)
		return (-1);
	return (count + 1);
}

int	ft_putnbr(int n)
{
	unsigned int	magnitude;
	int				count;

	magnitude = (unsigned int)n;
	if (n < 0)
	{
		if (ft_putchar('-') < 0)
			return (-1);
		magnitude = 0u - magnitude;
		count = ft_putnbr_base(magnitude, DEC, 10);
		if (count < 0)
			return (-1);
		return (count + 1);
	}
	return (ft_putnbr_base(magnitude, DEC, 10));
}
