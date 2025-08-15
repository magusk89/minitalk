/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_client.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 15:52:50 by alebarbo          #+#    #+#             */
/*   Updated: 2025/08/16 00:45:32 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_minitalk.h"

static void	ft_signal_sending(pid_t server_pid, char *msg)
{
	int		i;
	int		bit;

	i = 0;
	bit = 0;
	while (1)
	{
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
		usleep(100);
	}
	exit(0);
}

int	main(int argc, char *argv[])
{
	if (argc != 3)
		return (ft_printf("Invalid number of arguments.\n"));
	ft_signal_sending(ft_atoi(argv[1]), argv[2]);
	return (0);
}
