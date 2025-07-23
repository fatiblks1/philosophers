/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monistop.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 12:05:11 by fbelkass          #+#    #+#             */
/*   Updated: 2025/07/23 16:35:46 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_usleep(int time_ms, t_info *info)
{
	long long	s;

	s = now_time();
	while (now_time() - s < (long long)time_ms)
	{
		if (death_check(info))
			break ;
		usleep(500);
	}
	return ;
}

int	check_all_full(t_info *info, int all_k)
{
	if (info->nb_times_eat != -1 && all_k == info->nb_philo)
	{
		pthread_mutex_lock(&info->end_sim);
		info->someone_died = 1;
		pthread_mutex_unlock(&info->end_sim);
		return (1);
	}
	return (0);
}

void	died_confirm(t_info *info, t_philo philo)
{
	pthread_mutex_lock(&info->end_sim);
	if (!info->someone_died)
	{
		info->someone_died = 1;
		pthread_mutex_lock(&info->print_lock);
		printf("%llu %d died\n", now_time() - info->start_time, philo.id);
		pthread_mutex_unlock(&info->print_lock);
	}
	pthread_mutex_unlock(&info->end_sim);
}

int	philo_died(t_info *info)
{
	int		i;
	int		all_k;
	t_philo	*philos;

	philos = info->philos;
	all_k = 0;
	i = 0;
	while (i < info->nb_philo)
	{
		pthread_mutex_lock(&philos[i].meals_mutex);
		if (info->time_die <= now_time() - philos[i].last_meal_time)
		{
			died_confirm(info, philos[i]);
			pthread_mutex_unlock(&philos[i].meals_mutex);
			return (0);
		}
		if (info->nb_times_eat != -1
			&& info->nb_times_eat <= philos[i].meals_eaten)
			all_k++;
		pthread_mutex_unlock(&philos[i].meals_mutex);
		i++;
	}
	if (check_all_full(info, all_k))
		return (0);
	return (1);
}

void	*monito(void *arg)
{
	t_info	*info;

	info = (t_info *)arg;
	while (1)
	{
		if (!philo_died(info))
			return (NULL);
		usleep(100);
	}
}
