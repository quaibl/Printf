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

#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>

int	print_string(char *str)
{
	int	count;

	count = 0;
	if (!str)
		str = "(null)";
	while (*str)
	{
		if (count == INT_MAX || write(1, str, 1) != 1)
			return (-1);
		str++;
		count++;
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;
	int		res;
	char	c;
	char	*str;

	count = 0;
	if (!format)
		return (-1);
	va_start(args, format);
	while (*format)
	{
		if (count == INT_MAX)
		{
			va_end(args);
			return (-1);
		}
		if (*format == '%' && *(format + 1) == 'c')
		{
			c = va_arg(args, int);
			if (count == INT_MAX || write(1, &c, 1) != 1)
			{
				va_end(args);
				return (-1);
			}
			count++;
			format += 2;
		}
		else if (*format == '%' && *(format + 1) == 's')
		{
			str = va_arg(args, char *);
			res = print_string(str);
			if (res == -1 || res > INT_MAX - count)
			{
				va_end(args);
				return (-1);
			}
			count += res;
			format += 2;
		}
		else
		{
			if (write(1, format, 1) != 1)
			{
				va_end(args);
				return (-1);
			}
			count++;
			format++;
		}
	}
	va_end(args);
	return (count);
}

int	main(void)
{
	ft_printf("Hello %c!\n", 'A');
	ft_printf("%s!\n", "I love my school");
	return (0);
}
