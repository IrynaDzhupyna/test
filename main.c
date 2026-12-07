/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irdzhupy <irdzhupy@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:54:33 by irdzhupy          #+#    #+#             */
/*   Updated: 2026/12/07 18:26:52 by irdzhupy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	cleanup(t_sim *sim)
{
	int	i;

	if (sim->dongles)
	{
		i = 0;
		while (i < sim->init_dongles)
			pthread_mutex_destroy(&sim->dongles[i++].mutex);
	}
	if (sim->mutexes_ready)
	{
		pthread_mutex_destroy(&sim->mutex_print);
		pthread_mutex_destroy(&sim->sim_state);
	}
	free(sim->dongles);
	free(sim->coders);
	sim->dongles = NULL;
	sim->coders = NULL;
}

int	error_exit(char *msg, t_sim *sim)
{
	fprintf(stderr, "%s", msg);
	cleanup(sim);
	return (1);
}

int	main(int argc, char **argv)
{
	t_sim	sim;

	//memset(&sim, 0, sizeof(t_sim));
	if (!init_simulation(argc, argv, &sim))
		return (error_exit("Simulation init failed\n", &sim));
	printf("All good\n");
//	printf("\nCHECK\n");
//	print_dongles(&sim);
//	print_coders(&sim);
//	if (!run_simulation(&sim))
//		return (error_exit("Can't run simulation\n", &sim));
	cleanup(&sim);
	return (0);
}
