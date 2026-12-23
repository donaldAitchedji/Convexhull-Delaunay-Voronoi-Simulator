#include "main.h"

//Initialiser et fermer SDL3
int main(int argc, char *argv[])
{
    bool exit_status = EXIT_FAILURE;
    Game *game = NULL;
    if (game_new(&game))
    {   printf("Game : %p\n",game);
        exit_status = EXIT_SUCCESS;
        printf("Game initialized perfectly....\n");
        printf("Window and Renderer created perfectly....\n");
        game_run(game);

    }
    printf("Game : %p\n",game);
    game_free(&game);
    printf("Game : %p\n",game);

    return exit_status;
}