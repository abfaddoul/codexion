/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   release.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 16:58:33 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 16:58:34 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle.h"
#include "time_utils.h"

void	release_dongle(t_dongle *dongle)
{
	if (!dongle)
		return ;
	pthread_mutex_lock(&dongle->mutex);
	dongle->in_use = 0;
	dongle->last_release_time = get_time_ms();
	pthread_mutex_unlock(&dongle->mutex);
}

void	release_both_dongles(t_dongle *left, t_dongle *right)
{
	release_dongle(left);
	if (right != left)
		release_dongle(right);
}
