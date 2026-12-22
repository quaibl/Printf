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
	int		a;
	int		b;
	int		n;
	const char	*format;

	n = 42;
	format = "c:%c s:%s p:%p d:%d i:%i u:%u x:%x X:%X %%\n";
	a = ft_printf(format, 'A', "42", (void *)&n, INT_MIN, INT_MAX,
			UINT_MAX, 255u, 255u);
	b = printf(format, 'A', "42", (void *)&n, INT_MIN, INT_MAX,
			UINT_MAX, 255u, 255u);
	printf("ft_printf: %d | printf: %d\n", a, b);
	fflush(stdout);
	if (a != b || a < 0)
		return (1);
	format = "Empty:[%s] NUL:[%c] d:%d zero:%u p:%p\n";
	a = ft_printf(format, "", 0, -42, 0u, (void *)0);
	b = printf(format, "", 0, -42, 0u, (void *)0);
	printf("ft_printf: %d | printf: %d\n", a, b);
	fflush(stdout);
	if (a != b || a < 0)
		return (1);
	a = ft_printf("%s\n", (char *)0);
	printf("NULL string: %d (expected 7)\n", a);
	if (a != 7 || ft_printf("") != 0)
		return (1);
	return (0);
} */
