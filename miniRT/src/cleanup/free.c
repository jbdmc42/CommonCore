/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaobarb <joaobarb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:41 by joaobarb          #+#    #+#             */
/*   Updated: 2026/12/02 14:18:41 by joaobarb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	free_objects(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->scene.obj_count)
	{
		free(data->scene.objs[i].obj);
		i++;
	}
	free(data->scene.objs);
}
