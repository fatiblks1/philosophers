/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_work.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 12:05:31 by fbelkass          #+#    #+#             */
/*   Updated: 2025/07/19 19:22:20 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	death_check(t_info *info)
{
	int	death;

	pthread_mutex_lock(&info->end_sim);
	death = info->someone_died;
	pthread_mutex_unlock(&info->end_sim);
	return (death);
}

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

int	eating(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	pthread_mutex_lock(philo->right_fork);
	if (death_check(philo->info))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return (0);
	}
	pthread_mutex_lock(&philo->info->print_lock);
	// if (!death_check(philo->info))
	// {
		printf("%llu %d has taken a fork\n", now_time()
			- philo->info->start_time, philo->id);
		printf("%llu %d has taken a fork\n", now_time()
			- philo->info->start_time, philo->id);
		printf("%llu %d is eating\n", now_time() - philo->info->start_time,
			philo->id);
	// }
	pthread_mutex_unlock(&philo->info->print_lock);
	pthread_mutex_lock(&philo->meals_mutex);
	philo->meals_eaten++;
	philo->last_meal_time = now_time();
	pthread_mutex_unlock(&philo->meals_mutex);
	ft_usleep(philo->info->time_eat, philo->info);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
	return (1);
}

int	sleep_think(t_philo *philo)
{
	if (death_check(philo->info))
		return (0);
	pthread_mutex_lock(&philo->info->print_lock);
	if (!death_check(philo->info))
		printf("%llu %d is sleeping\n", now_time() - philo->info->start_time,
			philo->id);
	pthread_mutex_unlock(&philo->info->print_lock);
	ft_usleep(philo->info->time_sleep, philo->info);
	if (death_check(philo->info))
		return (0);
	pthread_mutex_lock(&philo->info->print_lock);
	if (!death_check(philo->info))
		printf("%llu %d is thinking\n", now_time() - philo->info->start_time,
			philo->id);
	pthread_mutex_unlock(&philo->info->print_lock);
	return (1);
}

void	sim_one_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	pthread_mutex_lock(&philo->info->print_lock);
	printf("%llu %d has taken a fork\n", now_time() - philo->info->start_time,
		philo->id);
	printf("%llu %d has taken a fork\n", now_time() - philo->info->start_time,
		philo->id);
	pthread_mutex_unlock(&philo->info->print_lock);
	ft_usleep(philo->info->time_die, philo->info);
	pthread_mutex_unlock(philo->left_fork);
	return ;
}

void	*philo_work(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->info->nb_philo == 1)
	{
		sim_one_philo(philo);
		return (NULL);
	}
	if (philo->id % 2 == 0)
		ft_usleep(1, philo->info);
	while (!death_check(philo->info))
	{
		if (!eating(philo))
			break ;
		if (!sleep_think(philo))
			break ;
	}
	return (NULL);
}
