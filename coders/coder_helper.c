/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_helper.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razimmer <razimmer@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 16:14:59 by razimmer          #+#    #+#             */
/*   Updated: 2026/04/30 16:30:00 by razimmer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	release_dongle(t_dongle *dongle, t_coder *coder)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->in_use = 0;
	dongle->available_at = get_time_ms() + coder->sim->params.dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}

int	wait_for_dongle(t_dongle *dongle, t_coder *coder)
{
	struct timespec	ts;
	long			wake_at;

	while (dongle->in_use
		|| get_time_ms() < dongle->available_at
		|| queue_getwinner(&dongle->queue,
			coder->sim->params.use_edf) != coder->id)
	{
		pthread_mutex_lock(&coder->sim->sim_lock);
		if (coder->sim->stop)
		{
			queue_pop(&dongle->queue, coder->sim->params.use_edf);
			pthread_mutex_unlock(&coder->sim->sim_lock);
			return (1);
		}
		pthread_mutex_unlock(&coder->sim->sim_lock);
		wake_at = get_time_ms() + 5;
		ts.tv_sec = wake_at / 1000;
		ts.tv_nsec = (wake_at % 1000) * 1000000L;
		pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
	}
	queue_pop(&dongle->queue, coder->sim->params.use_edf);
	return (0);
}

int	acquire_dongle(t_dongle *dongle, t_coder *coder)
{
	t_queue_entry	entry;

	entry.coder_id = coder->id;
	entry.arrival_time = get_time_ms();
	entry.deadline = coder->last_compile_start
		+ coder->sim->params.time_to_burnout;
	pthread_mutex_lock(&dongle->mutex);
	queue_insert(&dongle->queue, entry);
	if (wait_for_dongle(dongle, coder))
		return (pthread_mutex_unlock(&dongle->mutex), 1);
	dongle->in_use = 1;
	pthread_mutex_unlock(&dongle->mutex);
	log_action(coder->sim, coder->id, "has taken a dongle");
	return (0);
}
