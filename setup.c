/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nade-lim <nade-lim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 15:31:09 by nade-lim          #+#    #+#             */
/*   Updated: 2025/03/11 19:01:49 by nade-lim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	ft_initialize_window(t_data *data)
{
	data->win_width = ft_map_width(data->map) * 32;
	data->win_height = ft_map_height(data->map) * 32;
	data->win = mlx_new_window(data->mlx, data->win_width, data->win_height,
			"Adventure");
	data->buffer = mlx_new_image(data->mlx, data->win_width, data->win_height);
}

void	ft_generate_background(t_data *data)
{
	ft_render_background_layer(data);
	ft_render_game_objects(data);
}

int	ft_init_mlx(t_data *data)
{
	data->mlx = mlx_init();
	if (!data->mlx)
	{
		ft_printf("Error: mlx init.\n");
		return (0);
	}
	ft_initialize_window(data);
	return (1);
}

int	ft_load_image(void *mlx, void **img, t_data *data, char *path)
{
	int		width;
	int		height;
	char	*error_msg;

	if (ft_strcmp(path, "assets/tile.xpm") == 0)
		error_msg = "Error: floor render";
	else if (ft_strcmp(path, "assets/rogue.xpm") == 0)
		error_msg = "Error: player render";
	else if (ft_strcmp(path, "assets/collectible.xpm") == 0)
		error_msg = "Error: collectible render";
	else if (ft_strcmp(path, "assets/wall.xpm") == 0)
		error_msg = "Error: wall render";
	else if (ft_strcmp(path, "assets/exit.xpm") == 0)
		error_msg = "Error: exit render";
	*img = mlx_xpm_file_to_image(mlx, path, &width, &height);
	if (!*img || (ft_strcmp(path, "assets/tile.xpm")
			== 0 && (height != 32 || width != 32)))
	{
		ft_printf("%s\n", error_msg);
		ft_free_map(data->map, data->map_height);
		mlx_destroy_window(data->mlx, data->win);
		return (0);
	}
	return (1);
}
