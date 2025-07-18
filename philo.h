/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 18:51:46 by fbelkass          #+#    #+#             */
/*   Updated: 2025/07/18 19:04:18 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
#define PHILO_H

#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

typedef struct s_info
{
    long nb_philo;
    long time_die;
    long time_eat;
    long time_sleep;
    long nb_times_eat;
    long long   start_time;
    int someone_died;
    struct s_philo  *philos;
    pthread_mutex_t *forks;
    pthread_mutex_t print_lock;
    pthread_mutex_t end_sim;
}t_info;

typedef struct s_allo
{
    void *p;
    struct s_allo *next;
}t_allo;

typedef struct s_philo
{
    int id;
    pthread_t   thread;
    int meals_eaten;
    long long   last_meal_time;
    t_info *info;
    pthread_mutex_t *left_fork;
    pthread_mutex_t *right_fork;
    pthread_mutex_t meals_mutex;
    struct s_philo  *next;
}t_philo;

long ft_atoi(char *nb);
int is_digit(char c);
void	*gar_coll(long size, int flag);
long long now_time(void);
t_philo *create_philo(t_info *info,int id);
void append_philo(t_philo **list,t_philo *new);
void print_error(char *s);
void *philo_work(void *arg);
void *monito(void *arg);
int death_check(t_info *info);
void ft_usleep(int time_ms,t_info *info);
#endif
