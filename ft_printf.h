/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fda-cruz <fda-cruz@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 12:51:06 by fda-cruz          #+#    #+#             */
/*   Updated: 2025/11/10 13:19:58 by fda-cruz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int	ft_putchr(unsigned char c);
int	ft_putstr(const char *str);
int	ft_putnbr(int nbr);
int	ft_putptr(unsigned long address);
int	ft_putunsnbr(unsigned int nbr);
int	ft_puthexa(unsigned int nbr, int is_upper);

int	ft_printf(const char *format, ...);
#endif