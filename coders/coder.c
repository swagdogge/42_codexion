/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razimmer <razimmer@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 18:16:33 by razimmer          #+#    #+#             */
/*   Updated: 2026/05/06 16:37:31 by razimmer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	compile(t_coder *coder, t_dongle *left, t_dongle *right)
{
	if (acquire_dongle(left, coder))
		return (1);
	pthread_mutex_lock(&coder->sim->sim_lock);
	if (coder->sim->stop)
	{
		pthread_mutex_unlock(&coder->sim->sim_lock);
		return (1);
	}
	pthread_mutex_unlock(&coder->sim->sim_lock);
	if (acquire_dongle(right, coder))
	{
		release_dongle(left, coder);
		return (1);
	}
	pthread_mutex_lock(&coder->last_compile_lock);
	coder->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&coder->last_compile_lock);
	log_action(coder->sim, coder->id, "is compiling");
	nap(coder->sim, coder->sim->params.time_to_compile);
	release_dongle(left, coder);
	release_dongle(right, coder);
	pthread_mutex_lock(&coder->coder_lock);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->coder_lock);
	return (0);
}

static void	debug_refactor(t_coder *coder)
{
	log_action(coder->sim, coder->id, "is debugging");
	nap(coder->sim, coder->sim->params.time_to_debug);
	log_action(coder->sim, coder->id, "is refactoring");
	nap(coder->sim, coder->sim->params.time_to_refactor);
}

static void	coder_helper(t_coder *coder, t_dongle *first, t_dongle *second)
{
	while (1)
	{
		if (compile(coder, first, second))
			break ;
		pthread_mutex_lock(&coder->sim->sim_lock);
		if (coder->sim->stop)
		{
			pthread_mutex_unlock(&coder->sim->sim_lock);
			break ;
		}
		pthread_mutex_unlock(&coder->sim->sim_lock);
		debug_refactor(coder);
	}
}

void	*coder_routine(void *arg)
{
	t_coder		*coder;
	t_dongle	*first;
	t_dongle	*second;
	int			n;

	coder = (t_coder *)arg;
	n = coder->sim->params.number_of_coders;
	if (((coder->id - 1) % n) < (coder->id % n))
	{
		first = &coder->sim->dongles[(coder->id - 1) % n];
		second = &coder->sim->dongles[coder->id % n];
	}
	else
	{
		first = &coder->sim->dongles[coder->id % n];
		second = &coder->sim->dongles[(coder->id - 1) % n];
	}
	coder_helper(coder, first, second);
	return (NULL);
}
