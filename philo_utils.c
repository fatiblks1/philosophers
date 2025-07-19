/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 12:05:35 by fbelkass          #+#    #+#             */
/*   Updated: 2025/07/19 13:37:19 by fbelkass         ###   ########.fr       */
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

// t_philo	*create_philo(t_info *info, int id)
// {
// 	t_philo	*philo;

// 	philo = malloc(sizeof(t_philo));
// 	if (!philo)
// 		return (NULL);
// 	philo->id = id;
// 	philo->last_meal_time = now_time();
// 	philo->meals_eaten = 0;
// 	philo->left_fork = NULL;
// 	philo->right_fork = NULL;
// 	pthread_mutex_init(&philo->meals_mutex, NULL);
// 	philo->info = info;
// 	philo->next = NULL;
// 	return (philo);
// }

// void	append_philo(t_philo **list, t_philo *new)
// {
// 	t_philo	*tmp;

// 	if (!*list)
// 	{
// 		*list = new;
// 		return ;
// 	}
// 	tmp = *list;
// 	while (tmp->next)
// 		tmp = tmp->next;
// 	tmp->next = new;
// }
