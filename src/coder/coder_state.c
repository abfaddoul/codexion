/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_state.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 15:45:17 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 15:45:19 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coder.h"
#include "logger.h"
#include "safe_access.h"

void	update_coder_state(t_coder *coder, t_coder_state new_state,
			char *message)
{
	if (!coder)
		return ;
	set_coder_state(coder, new_state);
	if (message)
		log_event(coder->sim, coder, message);
}
