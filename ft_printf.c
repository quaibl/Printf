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

#include "ft_printf.h"

static int	handle_format(char specifier, va_list *args)
{
	if (specifier == 'c')
		return (ft_putchar(va_arg(*args, int)));
	if (specifier == 's')
		return (ft_putstr(va_arg(*args, char *)));
	if (specifier == 'p')
		return (ft_putptr(va_arg(*args, void *)));
	if (specifier == 'd' || specifier == 'i')
		return (ft_putnbr(va_arg(*args, int)));
	if (specifier == 'u')
		return (ft_putnbr_base(va_arg(*args, unsigned int), DEC, 10));
	if (specifier == 'x')
		return (ft_putnbr_base(va_arg(*args, unsigned int), HEX_LOW, 16));
	if (specifier == 'X')
		return (ft_putnbr_base(va_arg(*args, unsigned int), HEX_UP, 16));
	if (specifier == '%')
		return (ft_putchar('%'));
	return (-1);
}

static int	parse_format(const char *format, va_list *args)
{
	int	count;
	int	n;

	count = 0;
	while (*format)
	{
		if (*format == '%')
			n = handle_format(*++format, args);
		else
			n = ft_putchar(*format);
		if (n < 0 || n > INT_MAX - count)
			return (-1);
		count += n;
		format++;
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;

	if (!format)
		return (-1);
	va_start(args, format);
	count = parse_format(format, &args);
	va_end(args);
	return (count);
}

/* #include <stdio.h>

int	main(void)
{
	int	a;
	int	b;

	a = ft_printf("%c %s %p %d %i %u %x %X %%\n",
			'A', "42", (void *)&a, -42, INT_MIN, UINT_MAX, 255u, 255u);
	b = printf("%c %s %p %d %i %u %x %X %%\n",
			'A', "42", (void *)&a, -42, INT_MIN, UINT_MAX, 255u, 255u);
	printf("ft_printf: %d | printf: %d\n", a, b);
	return (a != b || a < 0);
} */
