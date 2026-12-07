/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irdzhupy <irdzhupy@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 13:34:12 by irdzhupy          #+#    #+#             */
/*   Updated: 2026/12/04 12:40:39 by irdzhupy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	print_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->arr.number_of_coders)
	{
		printf("\nCoder ID: %i\n", sim->coders[i].id);
		printf("Last Compiled: %lu\n", sim->coders[i].last_compiled);
		printf("Compiled: %i\n", sim->coders[i].compile_count);
		printf("Left Dongle ID: %i\n", sim->coders[i].left_dongle->id);
		printf("Right Dongle ID: %i\n", sim->coders[i].right_dongle->id);
		i++;
	}
}

int	init_coders(t_sim *sim)
{
	int	i;
	int	last;

	sim->coders = malloc(sim->arr.number_of_coders * sizeof(t_coder));
	if (!sim->coders)
		return (0);
	i = 0;
	last = sim->arr.number_of_coders - 1;
	while (i < sim->arr.number_of_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].left_dongle = &sim->dongles[i];
		if (sim->coders[i].id == 1)
			sim->coders[i].right_dongle = &sim->dongles[last];
		else
			sim->coders[i].right_dongle = &sim->dongles[i - 1];
		sim->coders[i].last_compiled = 0;
		sim->coders[i].compile_count = 0;
		i++;
	}
	return (1);
}
