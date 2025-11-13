/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fda-cruz <fda-cruz@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 11:35:51 by fda-cruz          #+#    #+#             */
/*   Updated: 2025/11/10 12:16:33 by fda-cruz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_toupper(char c, int is_upper)
{
	if (is_upper == 1)
		return (c);
	if (c >= 'A' && c <= 'F')
		return (c + 32);
	return (c);
}

int	ft_putunsnbr(unsigned int nbr)
{
	char	c;
	int		count;

	if (nbr / 10 == 0)
	{
		c = nbr + '0';
		if (write(1, &c, 1) == -1)
			return (-1);
		return (1);
	}
	count = ft_putunsnbr(nbr / 10);
	c = (nbr % 10) + '0';
	if (count == -1 || ft_putchr(c) == -1)
		return (-1);
	return (count + 1);
}

int	ft_puthexa(unsigned int nbr, int is_upper)
{
	char	c;
	int		count;
	char	*characters;

	characters = "0123456789ABCDEF";
	if (nbr / 16 == 0)
	{
		c = ft_toupper(characters[nbr % 16], is_upper);
		if (ft_putchr(c) == -1)
			return (-1);
		return (1);
	}
	count = ft_puthexa(nbr / 16, is_upper);
	c = ft_toupper(characters[nbr % 16], is_upper);
	if (ft_putchr(c) == -1)
		return (-1);
	return (count + 1);
}
