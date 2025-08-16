/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_server.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 01:54:30 by alebarbo          #+#    #+#             */
/*   Updated: 2025/08/16 01:42:20 by alebarbo         ###   ########.fr       */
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

static void	ft_pid_processing(pid_t *client_pid)
{
	pid_t		temp_pid;
	long int	bit;

	bit = 1;
	temp_pid = 0;
	g_signal = 0;
	while (1)
	{
		pause();
		if (g_signal)
			temp_pid |= bit;
		bit += bit;
		if (bit > INT_MAX)
			break ;
	}
	*client_pid = temp_pid;
}

static void	ft_msg_processing(pid_t *client_pid)
{
	int				bit;
	unsigned char	c;

	bit = 1;
	c = 0;
	g_signal = 0;
	while (1)
	{
		pause();
		if (g_signal)
			c |= bit;
		bit += bit;
		if (bit > 128)
		{
			if (!c)
			{
				ft_printf("\n");
				kill(*client_pid, SIGUSR1);
				ft_pid_processing(client_pid);
			}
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
	pid_t			client_pid;

	client_pid = 0;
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
	ft_pid_processing(&client_pid);
	ft_msg_processing(&client_pid);
	return (0);
}
