/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_client.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 15:52:50 by alebarbo          #+#    #+#             */
/*   Updated: 2025/08/16 00:16:57 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_minitalk.h"

int	main(int argc, char *argv[])
{
	pid_t	server_pid;
	int		i;
	int		bit;

	if (argc != 3)
		return (ft_printf("Invalid number of arguments.\n"));
	server_pid = ft_atoi(argv[1]);
	i = 0;
	bit = 0;
	while (1)
	{
		if ((unsigned char)argv[2][i] & (1 << bit))
			kill(server_pid, SIGUSR2);
		else
			kill(server_pid, SIGUSR1);
		bit++;
		if (bit > 7)
		{
			if (!argv[2][i])
				break;
			i++;
			bit = 0;
		}
		usleep(100);
	}
	return (0);
}
