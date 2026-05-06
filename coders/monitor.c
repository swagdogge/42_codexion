/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razimmer <razimmer@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 22:59:42 by razimmer          #+#    #+#             */
/*   Updated: 2026/04/30 16:29:54 by razimmer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	check_burnout(t_sim *sim, long now)
{
	int	i;

	i = 0;
	while (i < sim->params.number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].last_compile_lock);
		if (now >= sim->coders[i].last_compile_start
			+ sim->params.time_to_burnout)
		{
			pthread_mutex_unlock(&sim->coders[i].last_compile_lock);
			pthread_mutex_lock(&sim->sim_lock);
			sim->stop = 1;
			pthread_mutex_unlock(&sim->sim_lock);
			log_action(sim, sim->coders[i].id, "burned out");
			wake_all_dongles(sim);
			return (1);
		}
		pthread_mutex_unlock(&sim->coders[i].last_compile_lock);
		i++;
	}
	return (0);
}

static int	check_all_done(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->params.number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].coder_lock);
		if (sim->coders[i].compile_count
			< sim->params.number_of_compiles_required)
			return (pthread_mutex_unlock(&sim->coders[i].coder_lock), 0);
		pthread_mutex_unlock(&sim->coders[i].coder_lock);
		i++;
	}
	pthread_mutex_lock(&sim->sim_lock);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->sim_lock);
	wake_all_dongles(sim);
	return (1);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		stopped;

	sim = (t_sim *)arg;
	while (1)
	{
		usleep(1000);
		pthread_mutex_lock(&sim->sim_lock);
		stopped = sim->stop;
		pthread_mutex_unlock(&sim->sim_lock);
		if (stopped)
			return (NULL);
		if (check_burnout(sim, get_time_ms()))
			return (NULL);
		if (check_all_done(sim))
			return (NULL);
	}
	return (NULL);
}
