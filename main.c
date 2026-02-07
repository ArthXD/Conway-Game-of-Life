#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <Windows.h>
#include "conway_logic.h"
#include "data_manager.h"
#include "player.h"


    int main(){

        Grid newgrid;
        Grid next_day;
        int next=1, choice=0;
        int neighbors;
        int height=0, width=0;
        int choice_map=0;
        
        PlayerList global_players = {0};
        Player *current_player = NULL;
        // Carrega os dados dos jogadores do players.bin
        load_players(&global_players); 

        // busca ou cria o usuário(login)
        login_user(&global_players, &current_player);

        srand(time(NULL));
        printf("--- Jogo da Vida de Conway ---\n");
        printf("--- Escolha o Tamanho do Mapa ---\n");
        printf("1. Pequeno (5x5)\n");
        printf("2. Medio (10x10)\n");
        printf("3. Grande (20x20)\n");
        printf("4. Tamanho Personalizado (Max 50x50/Min 5x5)\n");

        while (1) {
            printf("Escolha o tamanho (1 a 4): ");
            if (scanf("%d", &choice_map) != 1) {
                while (getchar() != '\n');
                printf("Entrada invalida. Digite um numero de 1 a 4.\n");
                continue;
            }
            if (choice_map < 1 || choice_map > 4) {
                while (getchar() != '\n');
                printf("Opcao invalida. Escolha apenas 1, 2, 3 ou 4.\n");
                continue;
            }
            while (getchar() != '\n');
            break;
        }
        select_map(choice_map, &height, &width);

        newgrid = NULL; 
        next_day = NULL;

        newgrid = create_grid(height, width); 
        next_day = create_grid(height, width);
        
        if (newgrid == NULL || next_day == NULL) {
        printf("Erro crítico na alocacao de memoria. Encerrando.\n");
        return EXIT_FAILURE;}

        printf("Memoria alocada com sucesso\n");
        
        run_main_menu(newgrid, next_day, height, width, &global_players, current_player);        
        
        destroy_grid(newgrid, height);
        destroy_grid(next_day, height);
        
        save_players(&global_players);
    
        printf("Memoria liberada com sucesso.\n");
        printf("Dados de jogadores salvos.\n");

    return 0;
    }
    