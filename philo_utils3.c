/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_utils3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 15:54:55 by fbelkass          #+#    #+#             */
/*   Updated: 2025/07/23 16:33:31 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	join_threads(t_philo *philos, int i)
{
	if (i > 0)
	{
		i--;
		while (i >= 0)
		{
			pthread_join(philos[i].thread, NULL);
			i--;
		}
	}
}
