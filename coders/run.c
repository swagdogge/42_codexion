/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razimmer <razimmer@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 19:19:55 by razimmer          #+#    #+#             */
/*   Updated: 2026/04/30 16:29:51 by razimmer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	launch_coders(t_sim *sim, pthread_t *threads)
{
	int	i;

	i = 0;
	while (i < sim->params.number_of_coders)
	{
		if (pthread_create(&threads[i], NULL, coder_routine,
				&sim->coders[i]) != 0)
			return (0);
		i++;
	}
	return (1);
}

static void	join_all(t_sim *sim, pthread_t *threads, pthread_t monitor)
{
	int	i;

	pthread_join(monitor, NULL);
	i = 0;
	while (i < sim->params.number_of_coders)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
}

int	run_sim(t_sim *sim)
{
	pthread_t	*threads;
	pthread_t	monitor;
	int			i;

	threads = malloc(sizeof(pthread_t) * sim->params.number_of_coders);
	if (!threads)
		return (0);
	sim ->start_time = get_time_ms();
	i = 0;
	while (i < sim->params.number_of_coders)
	{
		sim->coders[i].last_compile_start = sim->start_time;
		i++;
	}
	if (pthread_create(&monitor, NULL, monitor_routine, sim) != 0)
		return (free(threads), 0);
	if (!launch_coders(sim, threads))
	{
		sim->stop = 1;
		wake_all_dongles(sim);
		join_all(sim, threads, monitor);
		return (free(threads), 0);
	}
	join_all(sim, threads, monitor);
	return (free(threads), 1);
}
