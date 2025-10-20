#include "cub3d.h"

int main()
{
    void *mlx = mlx_init();
    mlx_destroy_display(mlx);
    free(mlx);
    return 0;
}