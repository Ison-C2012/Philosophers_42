/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   waiter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keitotak <keitotak@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 15:57:28 by keitotak          #+#    #+#             */
/*   Updated: 2026/06/04 18:09:29 by keitotak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	set_flag(t_shared *shared)
{
	pthread_mutex_lock(&shared->flag);
	shared->stop_flag = FLAG_UP;
	pthread_mutex_unlock(&shared->flag);
}

static bool	check_starvation(t_philo *p)
{
	int			i;
	int			nb_philo;
	long long	pt;

	i = 0;
	nb_philo = p[0].shared->nb_philo;
	while (i < nb_philo)
	{
		pt = get_elapsed_time(p[i].shared);
		pthread_mutex_lock(&p[i].meal_time);
		if (pt - p[i].last_meal_time >= p->shared->time_to_die)
		{
			pthread_mutex_unlock(&p[i].meal_time);
			set_flag(p->shared);
			died(&p[i]);
			return (false);
		}
		pthread_mutex_unlock(&p[i].meal_time);
		i++;
	}
	return (true);
}

static bool	check_termination(t_philo *p)
{
	int	i;
	int	nb_philo;

	if (p->shared->nb_must_eat == 0)
		return (true);
	i = 0;
	nb_philo = p[0].shared->nb_philo;
	while (i < nb_philo)
	{
		pthread_mutex_lock(&p[i].meal_nb);
		if (p[i].nb_eat < p->shared->nb_must_eat)
		{
			pthread_mutex_unlock(&p[i].meal_nb);
			return (true);
		}
		pthread_mutex_unlock(&p[i].meal_nb);
		i++;
	}
	set_flag(p->shared);
	return (false);
}

static void	*waiter_routine(void *p)
{
	t_philo	*philos;

	philos = (t_philo *)p;
	while ((check_termination(philos)) && (check_starvation(philos)))
		usleep(TIME_TO_USLEEP_FOR_WAITER);
	return (NULL);
}

int	waiter(t_philo *philos)
{
	pthread_t	waiter;

	if (pthread_create(&waiter, NULL, &waiter_routine, (void *)philos))
		return (EXIT_FAILURE);
	if (pthread_join(waiter, NULL))
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

/*
	long long timer=get_time_us();
	loop();
	printf("\n\n\033[31mloop time: %lld\033[0m\n\n", get_time_us() - timer);
*/
