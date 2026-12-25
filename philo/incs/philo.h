/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keitotak <keitotak@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/03 18:03:33 by keitotak          #+#    #+#             */
/*   Updated: 2026/06/04 18:14:23 by keitotak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H 
# define PHILO_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>
# include <string.h>
# include <limits.h>
# include <pthread.h>
# include <sys/time.h>

# define S_TO_US 1000000
# define MS_TO_US 1000
# define FLAG_OFF 0
# define FLAG_UP 1
# define ID_ONE 1
# define TIME_TO_USLEEP 1000
# define TIME_TO_FT_USLEEP 500
# define TIME_TO_USLEEP_FOR_WAITER 100
# define TIME_TO_USLEEP_FOR_START 10

typedef struct s_shared
{
	int				nb_philo;
	long long		time_to_die;
	long long		time_to_eat;
	long long		time_to_sleep;
	long long		time_to_think;
	int				nb_must_eat;
	long long		time_of_beginning;
	int				created_thread_nb;
	int				start_flag;
	int				stop_flag;
	pthread_mutex_t	*forks;
	pthread_mutex_t	start;
	pthread_mutex_t	flag;
	pthread_mutex_t	print;
}	t_shared;

typedef struct s_philo
{
	int				id;
	int				nb_eat;
	long long		last_meal_time;
	t_shared		*shared;
	pthread_t		th;
	pthread_mutex_t	meal_nb;
	pthread_mutex_t	meal_time;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
}	t_philo;

//ft_atoi.c
int			ft_atoi(const char *nptr);
int			ft_isdigit(char c);

//valid.c
bool		is_positive_numbers(char **av);
bool		is_overflow(char **av);
size_t		ft_strlen(char *s);

//mutex.c
int			init_mutex(t_shared *shared);
int			destroy_mutex(pthread_mutex_t *mutex, int i);

//philo.c
int			philo(t_shared *shared);

//philo_helpher.c
int			join_philo(t_philo *philos, int nb);
int			destroy_mutex_philo(t_philo *philos, int nb);

//philo_routine.c
void		*philo_routine(void *p);
bool		check_stop(t_shared *shared);

//waiter.c
int			waiter(t_philo *philos);

//fork.c
void		take_forks(t_philo *p);
void		put_forks(t_philo *p);

//status.c
void		eating(t_philo *p);
void		sleeping(t_philo *p);
void		thinking(t_philo *p, long long time);
void		thinking_1(t_philo *p);
void		died(t_philo *p);

//print.c
void		err_msg(void);
void		print_shared(t_shared *shared);
void		print_status(t_philo *p, char *s);
void		print_died(t_philo *p, char *s);

//time.c
long long	get_time_us(void);
long long	get_elapsed_time(t_shared *shared);
void		ft_usleep(long long time, t_shared *shared);

#endif
