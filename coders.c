/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irdzhupy <irdzhupy@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 13:34:12 by irdzhupy          #+#    #+#             */
/*   Updated: 2026/12/07 20:55:27 by irdzhupy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	print_coders(t_sim *sim)
{
	int	i;
	t_coder	*c;

	i = 0;
	while (i < sim->arr.number_of_coders)
	{
		c = &sim->coders[i];
		printf("\nCoder ID: %i\n", sim->coders[i].id);
		printf("Last Compiled: %lu\n", sim->coders[i].last_compiled);
		printf("Compiled: %i\n", sim->coders[i].compile_count);
		printf("Left Dongle ID: %i\n", sim->coders[i].left_dongle->id);
		if (c->right_dongle)
			printf("Right Dongle ID: %i\n", sim->coders[i].right_dongle->id);
		else
			printf("Right Dongle ID: none\n");
		i++;
	}
}

static void assign_dongles(t_sim *sim, t_coder *coder, int i)
{
	int	n;

	n = sim->arr.number_of_coders;
	coder->left_dongle = &sim->dongles[i];
	if (n == 1)
		coder->right_dongle = NULL;
	else
		coder->right_dongle = &sim->dongles[(i + n - 1) %n];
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
		sim->coders[i].last_compiled = 0;
		sim->coders[i].compile_count = 0;
		assign_dongles(sim, &sim->coders[i], i);
		i++;
	}
	return (1);
}

static void	*lonely_coder(t_coder *coder)
{
	pthread_mutex_lock(&coder->left_dongle->mutex);
	print_status(coder, "has taken a dongle");
	while (!is_stopped(coder->sim))
		usleep(500);
	pthread_mutex_unlock(&coder->left_dongle->mutex);
	return (NULL);
}


void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->right_dongle == NULL)
		return (lonely_coder(coder));
	while (!is_stopped(coder->sim))
	{
		//try to take two dongles
		//comile
		print_status(coder, "is compiling");
		usleep(500);
		//release dongles
		//debug
		print_status(coder, "is debugging");
		usleep(500);
		//refactor
		print_status(coder, "is refactoring");
		usleep(500);
	}
	return (NULL);
}
