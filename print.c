/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irdzhupy <irdzhupy@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:15:02 by irdzhupy          #+#    #+#             */
/*   Updated: 2026/12/07 20:45:28 by irdzhupy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	print_status(t_coder *coder, char *msg)
{
	t_sim	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&sim->mutex_print);
	if (!is_stopped(sim))
		printf("%lu %i %s\n", get_current_time() - sim->start_time, coder->id, msg);
	pthread_mutex_unlock(&sim->mutex_print);
}

bool	is_stopped(t_sim *sim)
{
	bool stop;

	pthread_mutex_lock(&sim->sim_state);
	stop = sim->stop_sim;
	pthread_mutex_unlock(&sim->sim_state);
	return (stop);
}
