/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaobarb <joaobarb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:41 by joaobarb          #+#    #+#             */
/*   Updated: 2026/12/02 16:06:08 by joaobarb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	free_mlx(t_mlx *mlx)
{
	if (!mlx || !mlx->mlxcon)
		return ;
	if (mlx->image)
		mlx_destroy_image(mlx->mlxcon, mlx->image);
	if (mlx->window)
		mlx_destroy_window(mlx->mlxcon, mlx->window);
	mlx_destroy_display(mlx->mlxcon);
	free(mlx->mlxcon);
}

void	free_objects(t_data *data)
{
	int	i;

	if (!data)
		return ;
	i = 0;
	while (data->scene.objs && i < data->scene.obj_count)
	{
		free(data->scene.objs[i].obj);
		i++;
	}
	free(data->scene.objs);
	free_mlx(&data->mlx);
}
