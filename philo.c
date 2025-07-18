

#include "philo.h"

int parss_args(char *arg)
{
    int i;

    i = 0;
    if(arg[i] && (arg[i] == '-' || arg[i] == '+'))
        i++;
    while (arg[i])
    {
        if(is_digit(arg[i]))
            i++;
        else
            return(0);
    }
    return(1);
}

int check_args(int c,t_info *info)
{
    if(info->nb_philo <= 0 || info->nb_philo > LONG_MAX)
        return(printf("error:invalid nb of philos\n"),0);
    if(info->time_die < 0 || info->time_die > LONG_MAX)
        return( printf("error:invalid time to die\n"),0);
    if(info->time_eat < 0 || info->time_eat > LONG_MAX)
        return(printf("error:invalid time to eat\n"),0);
    if(info->time_sleep < 0 || info->time_sleep >LONG_MAX)
        return(printf("error:invalid time to sleep\n"),0);
    if(c == 6 && (info->nb_times_eat <= 0 || info->nb_times_eat > LONG_MAX))
        return(printf("error:invalid nb of philos\n"),0);
    return(1);
}

int parss_philo(int c, char **v,t_info *info)
{
    if(c == 5 || c == 6)
    {
        if(!parss_args(v[1]) || !parss_args(v[2]) ||!parss_args(v[3])
             || !parss_args(v[4]) || (c == 6 && !parss_args(v[5])))
        {
            printf("all args must be positive integers");
            return(0);
        }
        info->nb_philo = ft_atoi(v[1]);
        info->time_die = ft_atoi(v[2]);
        info->time_eat = ft_atoi(v[3]);
        info->time_sleep = ft_atoi(v[4]);
        if(c == 6)
            info->nb_times_eat = ft_atoi(v[5]);
        else
            info->nb_times_eat = -1;
        if(!check_args(c,info))
            return(0);
    }
    else
    {
        printf("number of args is incorrect\n");
        return(0);
    }
    return(1);
}

int init_forks_philos(t_info *info,t_philo **philos,pthread_mutex_t *forks)
{
    int i;
    t_philo *tmp;
	t_philo *new;

    i = 0;
    while (i < info->nb_philo)
    {
        if(pthread_mutex_init(&forks[i],NULL) != 0)
            print_error("Mutex initialization failed");
        i++;
    }
    info->forks = forks;
    i = 0;
    while(i < info->nb_philo)
    {
		new = create_philo(info,i +1);
		if(!new)
			return(0);
        append_philo(philos,create_philo(info,i +1));
        i++;
    }
    tmp = *philos;
    while (tmp->next)
        tmp = tmp->next;
    tmp->next = *philos;
    info->philos = *philos;
    i = 0;
    tmp = *philos;
    while(i < info->nb_philo)
    {
        tmp->left_fork = &forks[i];
        tmp->right_fork = &forks[(i + 1) % info->nb_philo];
		tmp = tmp->next;
        i++;
    }
	return(1);
}

void create_joid_threads(t_info *info,t_philo *philos)
{
    pthread_t monitor;
    int i;
    t_philo *tmp;

    i = 0;
    tmp = philos;
    while(i < info->nb_philo)
    {
        if(pthread_create(&tmp->thread,NULL,philo_work,tmp) != 0)
            print_error("Thread creation failed");
        tmp = tmp->next;
        i++;
    }
    if(pthread_create(&monitor,NULL,monito,info) != 0)
            print_error("Thread creation failed");
    pthread_join(monitor,NULL);
    tmp = philos;
    i = 0;
    while (i < info->nb_philo)
    {
        pthread_join(tmp->thread,NULL);
        tmp = tmp->next;
        i++;
    }
}

int main(int argc,char **argv)
{
    t_info info;
    t_philo *philos;
    pthread_mutex_t *forks;

    if (!parss_philo(argc, argv, &info))
	    return (0);
    else if(parss_philo(argc,argv,&info))
    {
        info.someone_died = 0;
        info.start_time = now_time();
        philos = NULL;
        forks = malloc(sizeof(pthread_mutex_t ) * info.nb_philo);
		if(!forks)
			return(0);
        if(!init_forks_philos(&info,&philos,forks))
			return(0);
        if(pthread_mutex_init(&info.end_sim,NULL) != 0)
            print_error("Mutex initialization failed");
        if(pthread_mutex_init(&info.print_lock,NULL) != 0)
            print_error("Mutex initialization failed");
        create_joid_threads(&info,philos);
        //function to destroy all mutexex
    }
    return(0);
}
