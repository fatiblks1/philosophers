/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 18:51:46 by fbelkass          #+#    #+#             */
/*   Updated: 2025/07/23 16:33:21 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_info
{
	long			nb_philo;
	long			time_die;
	long			time_eat;
	long			time_sleep;
	long			nb_times_eat;
	long long		start_time;
	int				someone_died;
	struct s_philo	*philos;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	end_sim;
}					t_info;

typedef struct s_allo
{
	void			*p;
	struct s_allo	*next;
}					t_allo;

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	int				meals_eaten;
	long long		last_meal_time;
	t_info			*info;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	meals_mutex;
}					t_philo;

long				ft_atoi(char *nb);
int					is_digit(char c);
long long			now_time(void);
int					parss_args(char *arg);
void				*philo_work(void *arg);
void				*monito(void *arg);
void				died_confirm(t_info *info, t_philo philo);
void				join_threads(t_philo *philos, int i);
int					death_check(t_info *info);
void				ft_usleep(int time_ms, t_info *info);
int					init_forks_philos(t_info *info, t_philo *philos,
						pthread_mutex_t *forks);
int					init_philo(t_info *info, int i, t_philo *philo,
						pthread_mutex_t *fork);
void				destroy_all(pthread_mutex_t *forks, int i, t_philo *philos,
						t_info *info);
void				clean_philo(t_philo *philos, pthread_mutex_t *forks,
						t_info *info);
int					init_all(t_info *info, t_philo *philos,
						pthread_mutex_t *forks);
int					allocate_all(t_philo **philos, pthread_mutex_t **forks,
						t_info *info);
int					death_check(t_info *info);

#endif
