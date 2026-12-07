/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irdzhupy <irdzhupy@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 11:09:03 by irdzhupy          #+#    #+#             */
/*   Updated: 2026/12/07 20:06:36 by irdzhupy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	compile(t_coder *coder)
{
}

int	debug(t_coder *coder)
{
}

int	refactor(t_coder *coder)
{
}

int	coder_routine(t_coder *coder)
{
	acquire_dongles(coder);
	compile();
	release_dongle();
	debug();
	refactor();
	return (1);
}
