/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 12:05:07 by fbelkass          #+#    #+#             */
/*   Updated: 2025/07/20 13:35:06 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	parss_args(char *arg)
{
	int	i;

	i = 0;
	if (arg[i] && (arg[i] == '-' || arg[i] == '+'))
		i++;
	while (arg[i])
	{
		if (is_digit(arg[i]))
			i++;
		else
			return (0);
	}
	return (1);
}

int	check_args(int c, t_info *info)
{
	if (info->nb_philo <= 0 || info->nb_philo > LONG_MAX)
		return (printf("error:invalid nb of philos\n"), 0);
	if (info->time_die < 0 || info->time_die > LONG_MAX)
		return (printf("error:invalid time to die\n"), 0);
	if (info->time_eat < 0 || info->time_eat > LONG_MAX)
		return (printf("error:invalid time to eat\n"), 0);
	if (info->time_sleep < 0 || info->time_sleep > LONG_MAX)
		return (printf("error:invalid time to sleep\n"), 0);
	if (c == 6 && (info->nb_times_eat <= 0 || info->nb_times_eat > LONG_MAX))
		return (printf("error:invalid nb of philos\n"), 0);
	return (1);
}

int	parss_philo(int c, char **v, t_info *info)
{
	if (c == 5 || c == 6)
	{
		if (!parss_args(v[1]) || !parss_args(v[2]) || !parss_args(v[3])
			|| !parss_args(v[4]) || (c == 6 && !parss_args(v[5])))
		{
			printf("all args must be positive integers");
			return (0);
		}
		info->nb_philo = ft_atoi(v[1]);
		info->time_die = ft_atoi(v[2]);
		info->time_eat = ft_atoi(v[3]);
		info->time_sleep = ft_atoi(v[4]);
		if (c == 6)
			info->nb_times_eat = ft_atoi(v[5]);
		else
			info->nb_times_eat = -1;
		if (!check_args(c, info))
			return (0);
	}
	else
	{
		printf("number of args is incorrect\n");
		return (0);
	}
	return (1);
}

int	init_forks_philos(t_info *info, t_philo *philos, pthread_mutex_t *forks)
{
	int	i;
	int j;
	
	i = 0;
	while (i < info->nb_philo)
	{
		if (pthread_mutex_init(&forks[i], NULL) != 0)
		{
			while(--i >=0 )
				pthread_mutex_destroy(&forks[i]);
			return(0);
		}
		i++;
	}
	info->forks = forks;
	i = 0;
	while (i < info->nb_philo)
	{
		philos[i].id = i + 1;
		philos[i].info = info;
		philos[i].left_fork = &forks[i];
		philos[i].right_fork = &forks[(i + 1) % info->nb_philo];
		philos[i].meals_eaten = 0;
		philos[i].last_meal_time = now_time();
		if (pthread_mutex_init(&philos[i].meals_mutex, NULL) != 0)
		{
			while(--i >= 0)
				pthread_mutex_destroy(&philos[i].meals_mutex);
			j = 0;
			while(j < info->nb_philo)
			{
				pthread_mutex_destroy(&forks[j]);
				j++;
			}
			return(0);
		}
		i++;
	}
	info->philos = philos;
	return (1);
}

int	create_join_threads(t_info *info, t_philo *philos)
{
	pthread_t	monitor;
	int			i;

	i = 0;
	while (i < info->nb_philo)
	{
		if (pthread_create(&philos[i].thread, NULL, philo_work,
				&philos[i]) != 0)
			return (0);
		i++;
	}
	if (pthread_create(&monitor, NULL, monito, info) != 0)
		return (0);
	if (pthread_join(monitor, NULL) != 0)
		return (0);
	i = 0;
	while (i < info->nb_philo)
	{
		if (pthread_join(philos[i].thread, NULL) != 0)
			return (0);
		i++;
	}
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

int	main(int argc, char **argv)
{
	t_info			info;
	t_philo			*philos;
	pthread_mutex_t	*forks;

	if (!parss_philo(argc, argv, &info))
		return (1);
	info.someone_died = 0;
	info.start_time = now_time();
	philos = malloc(sizeof(t_philo) * info.nb_philo);
	if (!philos)
		return (1);
	info.philos = philos;
	forks = malloc(sizeof(pthread_mutex_t) * info.nb_philo);
	if (!forks)
	{
		free(philos);
		return (1);
	}
	if (pthread_mutex_init(&info.end_sim, NULL) != 0)
	{
		free(philos);
		free(forks);
		return (1);
	}
	if (pthread_mutex_init(&info.print_lock, NULL) != 0)
	{
		free(philos);
		free(forks);
		pthread_mutex_destroy(&info.end_sim);
		return (1);
	}
	if (!init_forks_philos(&info, philos, forks))
	{
		pthread_mutex_destroy(&info.end_sim);
		pthread_mutex_destroy(&info.print_lock);
		free(philos);
		free(forks);
		return (1);
	}
	if (!create_join_threads(&info, philos))
	{
		clean_philo(philos, forks, &info);
		return (1);
	}
	clean_philo(philos, forks, &info);
	return (0);
}
