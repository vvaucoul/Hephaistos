/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printk.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vvaucoul <vvaucoul@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/06/22 15:06:11 by vvaucoul          #+#    #+#             */
/*   Updated: 2024/10/26 11:14:16 by vvaucoul         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <charon.h>
#include <ctype.h>
#include <stdio.h>
#include <stdio/printk.h>
#include <string.h>

printk_t _g_printk = {0}; // Initialize all members to 0

static void (*g_putc)(char) = NULL;

void printk_set_output(void (*putc)(char)) {
	g_putc = putc;
}

void printk_putchar(char c) {
	if (g_putc != NULL) {
		g_putc(c);
	}
}

static int kprint_mod(const char *format, uint32_t i) {
	_g_printk.is_neg_space = (format[i] == __SPE_NEG);
	if (_g_printk.is_neg_space) {
		++i;
	}

	_g_printk.use_zero = (format[i] == __SPE_ZERO);
	if (_g_printk.use_zero) {
		++i;
	}

	_g_printk.space = 0;
	while (isdigit(format[i])) {
		_g_printk.space = _g_printk.space * 10 + (format[i] - 0x30);
		i++;
	}

	_g_printk.precision = -1;
	if (format[i] == __SPE_DOT) {
		i++;
		if (format[i] == __SPE_STAR) {
			_g_printk.precision = va_arg(_g_printk.args, int);
			i++;
		} else {
			_g_printk.precision = 0;
			while (isdigit(format[i])) {
				_g_printk.precision = _g_printk.precision * 10 + (format[i] - 0x30);
				i++;
			}
		}
	}

	// Use a switch statement instead of if-else chain
	switch (format[i]) {
		case __DEL_MOD:
			i = __kpf_manage_mod(format, i);
			break;
		case __DEL_C:
			__kpf_manage_char();
			break;
		case __DEL_D:
		case __DEL_I:
			__kpf_manage_nbr();
			break;
		case __DEL_S:
			__kpf_manage_str();
			break;
		case __DEL_P:
			__kpf_manage_ptr();
			break;
		case __DEL_U:
			__kpf_manage_unsigned();
			break;
		case __DEL_X:
			__kpf_manage_hexa();
			break;
		case __DEL_F:
			__kpf_manage_float();
			break;
		case 'l':
			switch (format[++i]) {
				case 'l':
					switch (format[++i]) {
						case 'x':
							__kpf_manage_long_long_hexa();
							break;
						case 'u':
							__kpf_manage_long_long_unsigned();
							break;
						case 'd':
							__kpf_manage_long_long_nbr();
							break;
						default:
							// Handle unexpected cases
							return i;
					}
					break;
				case 'd':
					__kpf_manage_long_nbr();
					break;
				case 'x':
					__kpf_manage_long_hexa();
					break;
				default:
					// Handle unexpected cases
					return i;
			}
			break;
		default:
			// Handle unexpected cases
			return i;
	}
	return (i);
}

static int printk_loop(const char *format) {
	uint32_t i = 0;
	int ret = 0;

	while (format[i]) {
		if (format[i] == __DEL_MOD) {
			i++;
			i = kprint_mod(format, i);
		} else {
			printk_putchar(format[i]);
		}
		++i;
	}
	return (ret);
}

uint32_t printk(const char *format, ...) {
	va_start(_g_printk.args, format);
	int ret = printk_loop(format);
	va_end(_g_printk.args);

	return (ret);
}
