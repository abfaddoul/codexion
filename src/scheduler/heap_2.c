/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 11:00:19 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/26 11:00:21 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "scheduler.h"
#include "codexion.h"

int	heap_peek(t_scheduler *sched, t_request *out)
{
	if (sched->size == 0)
		return (0);
	*out = sched->queue[0];
	return (1);
}
