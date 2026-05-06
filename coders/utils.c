/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razimmer <razimmer@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/03 23:20:26 by razimmer          #+#    #+#             */
/*   Updated: 2026/04/30 16:29:49 by razimmer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}

void	log_action(t_sim *sim, int coder_id, char *msg)
{
	pthread_mutex_lock(&sim->log_mutex);
	pthread_mutex_lock(&sim->sim_lock);
	if (sim->stop == 0 || strcmp(msg, "burned out") == 0)
		printf("%ld %d %s\n", get_time_ms() - sim->start_time, coder_id, msg);
	pthread_mutex_unlock(&sim->sim_lock);
	pthread_mutex_unlock(&sim->log_mutex);
}

void	wake_all_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->params.number_of_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}

void	nap(t_sim *sim, long ms)
{
	long	end;

	end = get_time_ms() + ms;
	while (get_time_ms() < end)
	{
		pthread_mutex_lock(&sim->sim_lock);
		if (sim-> stop)
		{
			pthread_mutex_unlock(&sim->sim_lock);
			break ;
		}
		pthread_mutex_unlock(&sim->sim_lock);
		usleep(100);
	}
}
