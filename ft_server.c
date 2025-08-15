/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_server.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 01:54:30 by alebarbo          #+#    #+#             */
/*   Updated: 2025/08/16 00:46:13 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_minitalk.h"

static int	g_signal;

static void	ft_signal_handler(int sig)
{
	if (sig == SIGUSR1)
		g_signal = 0;
	if (sig == SIGUSR2)
		g_signal = 1;
}

static void	ft_signal_processing(void)
{
	int				bit;
	unsigned char	c;

	bit = 1;
	c = 0;
	while (1)
	{
		pause();
		if (g_signal)
			c |= bit;
		bit += bit;
		if (bit > 128)
		{
			if (!c)
				ft_printf("\n");
			ft_printf("%c", c);
			bit = 1;
			c = 0;
		}
	}
}

int	main(void)
{
	sigset_t		sig_set;
	t_sigaction		sig_action;

	sigemptyset(&sig_set);
	sigaddset(&sig_set, SIGUSR1);
	sigaddset(&sig_set, SIGUSR2);
	sig_action.sa_handler = ft_signal_handler;
	sig_action.sa_mask = sig_set;
	sig_action.sa_flags = 0;
	if (sigaction(SIGUSR1, &sig_action, 0)
		|| sigaction(SIGUSR2, &sig_action, 0))
		return (0);
	ft_printf("Server startup. PID: %d\n", getpid());
	ft_signal_processing();
	return (0);
}
