

#include "philo.h"

int check_all_full(t_info *info,int all_k)
{
	if(info->nb_times_eat != -1 && all_k == info->nb_philo)
	{
		pthread_mutex_lock(&info->end_sim);
		info->someone_died = 1;
		pthread_mutex_unlock(&info->end_sim);
		return(1);
	}
	return(0);
}

int philo_died(t_info *info)
{
	int i;
	int	all_k;
	t_philo *tmp;

	tmp = info->philos;
	all_k = 0;
	i = 0;
	while (i < info->nb_philo)
	{
		pthread_mutex_lock(&tmp->meals_mutex);
		if(info->time_die < now_time() - tmp->last_meal_time)
		{
			pthread_mutex_lock(&info->print_lock);
			printf("%llu %d died\n",now_time() - info->start_time,tmp->id);
			pthread_mutex_unlock(&info->print_lock);
			pthread_mutex_lock(&info->end_sim);
			info->someone_died = 1;
			pthread_mutex_unlock(&info->end_sim);
			pthread_mutex_unlock(&tmp->meals_mutex);
			return(0);
		}
		if(info->nb_times_eat != -1 && info->nb_times_eat <= tmp->meals_eaten)
			all_k++;
		pthread_mutex_unlock(&tmp->meals_mutex);
		tmp = tmp->next;
		i++;
	}
	if(check_all_full(info,all_k))
		return(0);
	return(1);
}

void *monito(void *arg)
{
    t_info *info;
    t_philo *tmp;
    info = (t_info *)arg;
    
	while (1)
	{
		if(!philo_died(info))
			return(NULL);
		usleep(1000);
	}
}
