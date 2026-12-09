/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irdzhupy <irdzhupy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:46:47 by irdzhupy          #+#    #+#             */
/*   Updated: 2026/12/09 20:11:53 by irdzhupy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	print_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	printf("\nDongles with Mutex: %i\n", sim->init_dongles);
	while (i < sim->arr.number_of_coders)
	{
		printf("\nDongle ID: %i\n", sim->dongles[i].id);
		printf("Mutex init: sucess\n");
		i++;
	}
}

int	init_dongles(t_sim *sim)
{
	int		i;

	sim->dongles = malloc(sim->arr.number_of_coders * sizeof(t_dongle));
	if (!sim->dongles)
		return (0);
	i = 0;
	sim->init_dongles = 0;
	while (i < sim->arr.number_of_coders)
	{
		sim->dongles[i].id = i + 1;
		sim->dongles[i].in_use = false;
		if (pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
			return (0);
		sim->init_dongles++;
		i++;
	}
	return (1);	
}

int	take_dongles_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->right_dongle->mutex);
	pthread_mutex_lock(&coder->left_dongle->mutex);
	if (coder->right_dongle->in_use == false)
		coder->right_dongle->in_use = true;
	else
		return (0);
	if (coder->left_dongle->in_use == false)
		coder->left_dongle->in_use = true;
	else
		return (0);
	print_status(coder, "has taken a dongle");
	print_status(coder, "is compiling");
	usleep(500);
	pthread_mutex_unlock(&coder->right_dongle->mutex);
	pthread_mutex_unlock(&coder->left_dongle->mutex);
	return (1);
}
