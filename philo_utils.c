/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 12:05:35 by fbelkass          #+#    #+#             */
/*   Updated: 2025/07/23 18:57:20 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	ft_atoi(char *nb)
{
	long	r;
	int		sign;
	int		i;

	i = 0;
	sign = 1;
	r = 0;
	while (nb[i] && (nb[i] == 32 || (nb[i] >= 9 && nb[i] <= 13)))
		i++;
	if (nb[i] && (nb[i] == '-' || nb[i] == '+'))
	{
		if (nb[i] == '-')
			sign = -1;
		i++;
	}
	while (nb[i] >= '0' && nb[i] <= '9')
	{
		if (r > r * 10 + (nb[i] - '0'))
			return (-1);
		r = r * 10 + (nb[i] - '0');
		i++;
	}
	return (r * sign);
}

int	is_digit(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

long long	now_time(void)
{
	struct timeval	time;
	long long		r;

	gettimeofday(&time, NULL);
	r = time.tv_sec * 1000 + time.tv_usec / 1000;
	return (r);
}

int	init_philo(t_info *info, int i, t_philo *philo, pthread_mutex_t *fork)
{
	philo->id = i + 1;
	philo->info = info;
	philo->left_fork = &fork[i];
	philo->right_fork = &fork[(i + 1) % info->nb_philo];
	philo->meals_eaten = 0;
	philo->last_meal_time = now_time();
	if (pthread_mutex_init(&philo->meals_mutex, NULL) != 0)
		return (0);
	return (1);
}

void	destroy_all(pthread_mutex_t *forks, int i, t_philo *philos,
		t_info *info)
{
	while (--i >= 0)
		pthread_mutex_destroy(&philos[i].meals_mutex);
	i = 0;
	while (i < info->nb_philo)
	{
		pthread_mutex_destroy(&forks[i]);
		i++;
	}
}
