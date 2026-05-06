/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razimmer <razimmer@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 16:38:02 by razimmer          #+#    #+#             */
/*   Updated: 2026/04/30 17:32:55 by razimmer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	queue_insert(t_queue *q, t_queue_entry entry)
{
	q->entries[q->size] = entry;
	q->size++;
}

int	queue_getwinner(t_queue *q, int use_edf)
{
	int	winner;

	if (q->size == 0)
		return (-1);
	if (q-> size == 1)
		return (q -> entries[0].coder_id);
	winner = 0;
	if (use_edf)
	{
		if (q->entries[1].deadline < q->entries[0].deadline)
			winner = 1;
	}
	else
	{
		if (q->entries[1].arrival_time < q->entries[0].arrival_time)
			winner = 1;
	}
	return (q->entries[winner].coder_id);
}

void	queue_pop(t_queue *q, int use_edf)
{
	int	winner;

	if (q->size == 0)
		return ;
	winner = 0;
	if (q->size == 1)
	{
		q->size--;
		return ;
	}
	if (use_edf)
	{
		if (q->entries[1].deadline < q->entries[0].deadline)
			winner = 1;
	}
	else
	{
		if (q->entries[1].arrival_time < q->entries[0].arrival_time)
			winner = 1;
	}
	q->entries[winner] = q->entries[q->size - 1];
	q->size--;
}
