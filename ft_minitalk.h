/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_minitalk.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 01:54:05 by alebarbo          #+#    #+#             */
/*   Updated: 2025/08/16 01:36:21 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_MINITALK_H
# define FT_MINITALK_H
# include <unistd.h>
# include <stdlib.h>
# include <signal.h>
# include <ft_printf.h>
# define INT_MAX 2147483647

typedef struct sigaction	t_sigaction;

int		ft_atoi(const char *nptr);

#endif