/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irdzhupy <irdzhupy@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 11:09:03 by irdzhupy          #+#    #+#             */
/*   Updated: 2026/12/09 20:40:02 by irdzhupy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	*lonely_coder(t_coder *coder)
{
	pthred_mutex_lock(&coder->left_dongle->mutex);
	print_status(coder, "has taken a dongle");
	while (!is_stopped(coder->sim))
		usleep(500);
	pthread_mutex_unlock(&coder->left_dongle->mutex);
	return (1);
}

static	int	take_dongles(t_coder *coder)
{
	//what if one of dongles is occupied?
	pthread_mutex_lock(&coder->right_dongle->mutex);
	pthread_mutex_lock(&coder->left_dongle->mutex);
	if (coder->right_dongle->in_use == true)
		return (0);
	if (coder->left_dongle->in_use == true)
		return (0);
	usleep(500);
	pthread_mutex_unlock(&coder->right_dongle->mutex);
	pthread_mutex_unlock(&coder->left_dongle->mutex);
	return (1);
}

//deciding which coder should do it comes before this
int	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->right_dongle == NULL)
		return (lonely_coder(coder));
	while (!is_stopped(coder->sim))
	{
		if (!take_dongles(coder))
		{
			//wait
			usleep(500);
		}
		print_status(coder, "is compiling");
		usleep(500);
		pthred_mutex_unlock(&coder->right_dongle->mutex);
		pthread_mutex_inlock(&coder->left_dongle->mutex);
		print_status(coder, "is debugging");
		usleep(500);
		print_status(coder, "is refactoring");
		usleep(500);
	}
	return (1);
}
