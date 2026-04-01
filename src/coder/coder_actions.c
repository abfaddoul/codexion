/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 15:48:40 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 15:48:42 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coder.h"
#include "logger.h"
#include "safe_access.h"
#include "time_utils.h"

void	coder_compile(t_coder *coder)
{
	if (!coder || get_stop(coder->sim))
		return ;
	set_last_compile_start(coder, get_time_ms());
	update_coder_state(coder, COMPILING, "is compiling");
	precise_sleep(coder->sim->config.time_to_compile);
	if (get_stop(coder->sim))
		return ;
	increment_compile_count(coder);
}

void	coder_debug(t_coder *coder)
{
	if (!coder || get_stop(coder->sim))
		return ;
	update_coder_state(coder, DEBUGGING, "is debugging");
	precise_sleep(coder->sim->config.time_to_debug);
}

void	coder_refactor(t_coder *coder)
{
	if (!coder || get_stop(coder->sim))
		return ;
	update_coder_state(coder, REFACTORING, "is refactoring");
	precise_sleep(coder->sim->config.time_to_refactor);
}
