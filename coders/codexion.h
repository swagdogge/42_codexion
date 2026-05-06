/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razimmer <razimmer@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 18:16:43 by razimmer          #+#    #+#             */
/*   Updated: 2026/04/30 16:29:56 by razimmer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <unistd.h>
# include <stdlib.h> //malloc
# include <stdio.h> //printf
# include <string.h>
# include <sys/time.h>
# include <limits.h>

typedef struct s_sim	t_sim;

typedef struct s_params {
	int		number_of_coders;
	long	time_to_burnout;
	long	time_to_compile;
	long	time_to_debug;
	long	time_to_refactor;
	int		number_of_compiles_required;
	long	dongle_cooldown;
	int		use_edf;
}	t_params;

typedef struct s_queue_entry {
	int		coder_id;
	long	arrival_time;
	long	deadline;
}	t_queue_entry;

typedef struct s_queue {
	t_queue_entry	entries[2];
	int				size;
}	t_queue;

typedef struct s_dongle {
	int					id;
	int					in_use;
	long				available_at;
	pthread_mutex_t		mutex;
	pthread_cond_t		cond;
	t_queue				queue;
}	t_dongle;

typedef struct s_coder {
	int				id;
	int				compile_count;
	long			last_compile_start;
	pthread_mutex_t	coder_lock;
	pthread_mutex_t	last_compile_lock;
	t_sim			*sim;
}	t_coder;

typedef struct s_sim
{
	t_params		params;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	sim_lock;
	int				stop;
	long			start_time;
}	t_sim;

//cleanup.c
void	cleanup_sim(t_sim *sim);

//coder.c
void	*coder_routine(void *arg);

//coder_helper.c
void	release_dongle(t_dongle *dongle, t_coder *coder);
int		wait_for_dongle(t_dongle *dongle, t_coder *coder);
int		acquire_dongle(t_dongle *dongle, t_coder *coder);

//init.c
int		init_sim(t_sim *sim);

//monitor_routine.c
void	*monitor_routine(void *arg);

//queue.c
int		queue_getwinner(t_queue *q, int use_edf);
void	queue_insert(t_queue *q, t_queue_entry entry);
void	queue_pop(t_queue *q, int use_edf);

//run.c
int		run_sim(t_sim *sim);

//utils.c
long	get_time_ms(void);
void	log_action(t_sim *sim, int coder_id, char *msg);
void	nap(t_sim *sim, long ms);
void	wake_all_dongles(t_sim *sim);

#endif