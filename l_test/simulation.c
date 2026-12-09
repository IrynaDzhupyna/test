/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irdzhupy <irdzhupy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:09:26 by irdzhupy          #+#    #+#             */
/*   Updated: 2026/12/07 19:15:16 by irdzhupy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_simulation(int argc, char **argv, t_sim *sim)
{
	if (!get_args(argc, argv, &sim->arr))
		return (0);
	if (!init_dongles(sim))
		return (0);
	if (!init_coders(sim))
		return (0);
	sim->start_time = 0;
	sim->stop_sim = false;
	if (pthread_mutex_init(&sim->sim_state, NULL) != 0)
		return (0);
	return (1);
}

//what is first check or init of all?
/*int	run_simulation(t_sim *sim)
{
	if (sim->arr.number_of_coders == 1)
	{
		printf("Not enough dongles\n");
		printf("Sleep for time_to_burnout and burnout\n");
		return (0);
	}
	sim->start_time = get_current_time();
	while (!sim->stop_sim)
	{
		//set a queue according to scheduler
		//take dongles
		//do routine
	}
	//while i < number_of_comiles_required
	//while no ones burnout
	return (1);
}*/
