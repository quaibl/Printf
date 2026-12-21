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

	count = 0;
	if (!format)
		return (-1);
	va_start(args, format);
	while (*format)
	{
		if (count == INT_MAX)
			return (-1);
		if (write(1, format, 1) != 1)
			return (-1);
		format++;
		count++;
	}
	va_end(args);
	return (count);
}

int	main(void)
{
	int count;

	count = 0;
	ft_printf("Hello");
	count = ft_printf("Hello");
	printf("%d\n", count);
	ft_printf("42");
	ft_printf("");
	ft_printf("Hello\n");
	ft_printf("ABC\0DEF");
	return (0);
}