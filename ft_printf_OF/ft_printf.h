/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:28:15 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/25 10:28:40 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stddef.h>

int		ft_printf(const char *s, ...);
int		choose_mode(va_list *ptr_ap, char c);
int		prtf_putchar(char c);
int		prtf_char(va_list *ptr_ap);
int		prtf_str(va_list *ptr_ap);
int		prtf_ptr(va_list *ptr_ap);
int		prtf_dec(va_list *ptr_ap);
int		prtf_u_int(va_list *ptr_ap);
int		prtf_hex_low(va_list *ptr_ap);
int		prtf_hex_upp(va_list *ptr_ap);
int		prtf_per(void);
int		prtf_err(char c);
int		prtf_putnbr_base(unsigned long n, char *base);
size_t	prtf_strlen(const char *s);

#endif
