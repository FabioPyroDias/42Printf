/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fda-cruz <fda-cruz@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 08:55:57 by fda-cruz          #+#    #+#             */
/*   Updated: 2025/11/10 18:14:33 by fda-cruz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchr(unsigned char c)
{
	return (write(1, &c, 1));
}

int	ft_putstr(const char *str)
{
	int	index;
	int	count;
	int	result;

	index = 0;
	count = 0;
	if (!str)
		return (write(1, "(null)", 6));
	while (str[index])
	{
		result = ft_putchr((unsigned char) str[index]);
		if (result == -1)
			return (-1);
		count += result;
		index++;
	}
	return (count);
}

int	ft_putnbr(int nbr)
{
	char	c;
	int		count;

	count = 0;
	if (nbr / 10 == 0)
	{
		if (nbr < 0)
		{
			count += write(1, "-", 1);
			nbr = -nbr;
		}
		c = nbr + '0';
		count += write(1, &c, 1);
		return (count);
	}
	count += ft_putnbr(nbr / 10);
	if (nbr < 0)
		c = '0' + -(nbr % 10);
	else
		c = '0' + (nbr % 10);
	return (count + write(1, &c, 1));
}

int	ft_putptr(unsigned long address)
{
	char	*characters;
	int		count;

	count = 0;
	if (address / 16 != 0)
		count = ft_putptr(address / 16);
	characters = "0123456789abcdef";
	if (address / 16 == 0)
	{
		if (ft_putstr("0x") == -1)
			return (-1);
		count += 2;
	}
	if (ft_putchr(characters[address % 16]) == -1)
		return (-1);
	count++;
	return (count);
}
