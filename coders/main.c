/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razimmer <razimmer@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 18:47:23 by razimmer          #+#    #+#             */
/*   Updated: 2026/04/30 16:29:58 by razimmer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	crazy_atoi(const char *str, long *out)
{
	long	res;
	int		i;

	res = 0;
	i = 0;
	if (str[i] == '-')
		return (0);
	if (str[i] == '+')
		i++;
	if (str[i] < '0' || str[i] > '9')
		return (0);
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + (str[i] - '0');
		if (res > 2147483647L)
			return (0);
		i++;
	}
	if (str[i] != '\0')
		return (0);
	*out = res;
	return (1);
}

static int	parse_nums(t_params *p, char **argv)
{
	long	n;

	if (!crazy_atoi(argv[1], &n) || n < 1)
		return (fprintf(stderr, "Invalid number_of_coders\n"), 0);
	p->number_of_coders = (int)n;
	if (!crazy_atoi(argv[2], &n) || n < 1)
		return (fprintf(stderr, "Invalid time_to_burnout\n"), 0);
	p->time_to_burnout = n;
	if (!crazy_atoi(argv[3], &n) || n < 1)
		return (fprintf(stderr, "Invalid time_to_compile\n"), 0);
	p->time_to_compile = n;
	if (!crazy_atoi(argv[4], &n) || n < 1)
		return (fprintf(stderr, "Invalid time_to_debug\n"), 0);
	p->time_to_debug = n;
	if (!crazy_atoi(argv[5], &n) || n < 1)
		return (fprintf(stderr, "Invalid time_to_refactor\n"), 0);
	p->time_to_refactor = n;
	return (1);
}

static int	parse_args(t_sim *sim, char **argv)
{
	long	n;

	if (!parse_nums(&sim->params, argv))
		return (0);
	if (!crazy_atoi(argv[6], &n) || n < 1)
		return (fprintf(stderr, "Invalid number_of_compiles_required\n"), 0);
	sim->params.number_of_compiles_required = (int)n;
	if (!crazy_atoi(argv[7], &n) || n < 0)
		return (fprintf(stderr, "Invalid dongle_cooldown\n"), 0);
	sim->params.dongle_cooldown = n;
	if (strcmp(argv[8], "fifo") != 0 && strcmp(argv[8], "edf") != 0)
		return (fprintf(stderr, "Scheduler must be 'fifo' or 'edf'\n"), 0);
	sim->params.use_edf = (strcmp(argv[8], "edf") == 0);
	return (1);
}

int	main(int argc, char **argv)
{
	t_sim	sim;

	if (argc != 9)
	{
		fprintf(stderr, "Usage: %s number_of_coders time_to_burnout "
			"time_to_compile time_to_debug time_to_refactor "
			"number_of_compiles_required dongle_cooldown scheduler\n", argv[0]);
		return (1);
	}
	memset(&sim, 0, sizeof(t_sim));
	if (!parse_args(&sim, argv))
		return (1);
	if (!init_sim(&sim))
	{
		fprintf(stderr, "Error: simulation initialization failed\n");
		cleanup_sim(&sim);
		return (1);
	}
	run_sim(&sim);
	cleanup_sim(&sim);
	return (0);
}
