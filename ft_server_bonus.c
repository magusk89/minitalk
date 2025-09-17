/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_server_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 01:54:30 by alebarbo          #+#    #+#             */
/*   Updated: 2025/09/17 14:17:00 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_minitalk_bonus.h"

static int	g_signal;

static void	ft_signal_handler(int sig)
{
	if (sig == SIGUSR1)
		g_signal = 0;
	if (sig == SIGUSR2)
		g_signal = 1;
}

static pid_t	ft_pid_processing(void)
{
	pid_t		temp_pid;
	long int	bit;

	bit = 1;
	temp_pid = 0;
	while (1)
	{
		g_signal = -1;
		while (g_signal == -1)
			;
		if (g_signal)
			temp_pid |= bit;
		bit += bit;
		if (bit > INT_MAX)
			return (temp_pid);
	}
}

static char	ft_msg_processing(pid_t client_pid)
{
	int				bit;
	unsigned char	c;

	bit = 1;
	c = 0;
	while (1)
	{
		g_signal = -1;
		kill(client_pid, SIGUSR2);
		while (g_signal == -1)
			;
		if (g_signal)
			c |= bit;
		bit += bit;
		if (bit > 128)
			return (c);
	}
}

static void	ft_server_loop(void)
{
	pid_t	client_pid;
	char	msg_char;

	while (1)
	{
		msg_char = 1;
		client_pid = ft_pid_processing();
		while (msg_char)
		{
			msg_char = ft_msg_processing(client_pid);
			ft_printf("%c", msg_char);
		}
		kill(client_pid, SIGUSR1);
		ft_printf("\n");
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
	ft_printf("Server PID: %d\n", getpid());
	ft_server_loop();
	return (0);
}
