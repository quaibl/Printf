/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mquaibl <mquaibl@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-21 09:21:11 by mquaibl           #+#    #+#             */
/*   Updated: 2026-12-21 09:21:11 by mquaibl          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <limits.h>
#include <stdio.h>
#include <stdarg.h>

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;
	char	c;

	count = 0;
	if (!format)
		return (-1);
	va_start(args, format);
	while (*format)
	{
		if (count == INT_MAX)
			return (va_end(args), -1);
		if (*format == '%' && *(format + 1) == 'c')
		{
			c = va_arg(args, int);
			if (write(1, &c, 1) != 1)
				return (va_end(args), -1);
			count++;
			format += 2;
		}
		else
		{
			if (write(1, format, 1) != 1)
				return (va_end(args), -1);
			count++;
			format++;
		}
	}
	va_end(args);
	return (count);
}

int	main(void)
{
	ft_printf("Hello %c!", 'A');
	return (0);
}