/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dprintf.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 10:24:54 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/19 11:35:37 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_DPRINTF_H
# define FT_DPRINTF_H

# include <unistd.h>
# include <stdarg.h>

int		ft_dprintf(int fd, const char *format, ...);
void	ft_check_print(const char format, va_list *ap, int *count, int fd);
void	ft_putptr(void *ptr, int *count, int fd);
void	ft_putnbrhex(unsigned long nb, char *s, int *count, int fd);
void	ft_putstr(char *str, int *count, int fd);
void	ft_putnbr(long nb, int *count, int fd);
void	ft_putchar(char c, int *count, int fd);

#endif
