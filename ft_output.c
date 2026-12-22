/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_output.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mquaibl <mquaibl@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-19 15:34:31 by mquaibl           #+#    #+#             */
/*   Updated: 2026-12-19 15:34:31 by mquaibl          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_putchar(int c)
{
	unsigned char	ch;

	ch = (unsigned char)c;
	if (write(1, &ch, 1) != 1)
		return (-1);
	return (1);
}

int	ft_putstr(const char *s)
{
	int	count;

	count = 0;
	if (!s)
		s = "(null)";
	while (*s)
	{
		if (count == INT_MAX || ft_putchar(*s) == -1)
			return (-1);
		count++;
		s++;
	}
	return (count);
}
