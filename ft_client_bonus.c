/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_client_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 15:52:50 by alebarbo          #+#    #+#             */
/*   Updated: 2025/09/17 13:04:02 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_minitalk_bonus.h"

static int	g_signal;

static void	ft_signal_handler(int sig)
{
	if (sig == SIGUSR1)
	{
		ft_printf("Received server signal. Messaging complete.\n");
		exit(0);
	}
	if (sig == SIGUSR2)
		g_signal = 1;
}

static void	ft_pid_sending(pid_t server_pid, pid_t client_pid)
{
	int		bit;

	bit = 0;
	while (1)
	{
		if (client_pid & (1 << bit))
			kill(server_pid, SIGUSR2);
		else
			kill(server_pid, SIGUSR1);
		bit++;
		if (bit > 31)
			break ;
		usleep(200);
	}
}

static void	ft_msg_sending(pid_t server_pid, char *msg)
{
	int		i;
	int		bit;

	i = 0;
	bit = 0;
	while (1)
	{
		g_signal = 0;
		if ((unsigned char)msg[i] & (1 << bit))
			kill(server_pid, SIGUSR2);
		else
			kill(server_pid, SIGUSR1);
		bit++;
		if (bit > 7)
		{
			if (!msg[i])
				break ;
			i++;
			bit = 0;
		}
		while (!g_signal)
			;
	}
	pause();
}

int	main(int argc, char *argv[])
{
	sigset_t		sig_set;
	t_sigaction		sig_action;

	if (argc != 3)
		return (ft_printf("Invalid number of arguments.\n"));
	sigemptyset(&sig_set);
	sigaddset(&sig_set, SIGUSR1);
	sigaddset(&sig_set, SIGUSR2);
	sig_action.sa_handler = ft_signal_handler;
	sig_action.sa_mask = sig_set;
	sig_action.sa_flags = 0;
	if (sigaction(SIGUSR1, &sig_action, 0)
		|| sigaction(SIGUSR2, &sig_action, 0))
		return (0);
	ft_pid_sending(ft_atoi(argv[1]), getpid());
	ft_msg_sending(ft_atoi(argv[1]), argv[2]);
	return (0);
}
