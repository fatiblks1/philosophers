/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_utils2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 13:21:35 by fbelkass          #+#    #+#             */
/*   Updated: 2025/07/23 21:26:05 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	parss_args(char *arg)
{
	int	i;

	i = 0;
	while (arg[i] && (arg[i] == ' ' || arg[i] == '\t'))
		i++;
	if (arg[i] && (arg[i] == '-' || arg[i] == '+'))
		i++;
	if (!is_digit(arg[i]))
		return (0);
	while (is_digit(arg[i]))
		i++;
	while (arg[i] && (arg[i] == ' ' || arg[i] == '\t'))
		i++;
	if (arg[i] != '\0')
		return (0);
	return (1);
}

void	clean_philo(t_philo *philos, pthread_mutex_t *forks, t_info *info)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&info->print_lock);
	pthread_mutex_destroy(&info->end_sim);
	while (i < info->nb_philo)
	{
		pthread_mutex_destroy(&philos[i].meals_mutex);
		i++;
	}
	free(philos);
	i = 0;
	while (i < info->nb_philo)
	{
		pthread_mutex_destroy(&forks[i]);
		i++;
	}
	free(forks);
}

int	init_all(t_info *info, t_philo *philos, pthread_mutex_t *forks)
{
	if (pthread_mutex_init(&info->end_sim, NULL) != 0)
	{
		free(philos);
		free(forks);
		return (0);
	}
	if (pthread_mutex_init(&info->print_lock, NULL) != 0)
	{
		free(philos);
		free(forks);
		pthread_mutex_destroy(&info->end_sim);
		return (0);
	}
	if (!init_forks_philos(info, philos, forks))
	{
		pthread_mutex_destroy(&info->end_sim);
		pthread_mutex_destroy(&info->print_lock);
		free(philos);
		free(forks);
		return (0);
	}
	return (1);
}

int	allocate_all(t_philo **philos, pthread_mutex_t **forks, t_info *info)
{
	*philos = malloc(sizeof(t_philo) * info->nb_philo);
	if (!*philos)
		return (0);
	info->philos = *philos;
	*forks = malloc(sizeof(pthread_mutex_t) * info->nb_philo);
	if (!*forks)
	{
		free(*philos);
		return (0);
	}
	return (1);
}

int	death_check(t_info *info)
{
	int	death;

	pthread_mutex_lock(&info->end_sim);
	death = info->someone_died;
	pthread_mutex_unlock(&info->end_sim);
	return (death);
}
