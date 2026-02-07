#include "player.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


//busca na lista
Player* find_player(PlayerList *pl, const char* username) {
    for (int i = 0; i < pl->count; i++) {
        if (strcmp(pl->list[i].username, username) == 0) {
            return &pl->list[i];
        }
    }
    return NULL;
}

// Carrega a lista de jogadores do arquivo binário
void load_players(PlayerList *pl) {
    FILE *f = fopen(PLAYER_DATA_FILE, "rb");
    if (f == NULL) {
        //se o arquivo não existir ou houver erro, inicializa a lista vazia
        pl->count = 0;
        printf("Aviso: Arquivo de jogadores nao encontrado. Iniciando nova lista.\n");
        return;
    }
    
    // Tenta ler a contagem de jogadores
    if (fread(&pl->count, sizeof(int), 1, f) != 1) {
        printf("Erro ao ler contagem de jogadores.\n");
        pl->count = 0;
        fclose(f);
        return;
    }
    
    // Limita a leitura 
    if (pl->count > MAX_PLAYERS) {
        pl->count = MAX_PLAYERS;
    }

    // Lê o bloco de dados 
    size_t items_read = fread(pl->list, sizeof(Player), pl->count, f);

    if (items_read != (size_t)pl->count) {
        printf("Aviso: Apenas %zu de %d jogadores lidos.\n", items_read, pl->count);
        pl->count = (int)items_read;
    }

    fclose(f);
    printf("Dados de %d jogadores carregados com sucesso.\n", pl->count);
}

// Salva a lista de jogadores no arquivo binário
void save_players(PlayerList *pl) {
    FILE *f = fopen(PLAYER_DATA_FILE, "wb");
    if (f == NULL) {
        perror("Erro ao salvar dados de jogadores");
        return;
    }
    
    // 1. Salva o numero de jogadores
    fwrite(&pl->count, sizeof(int), 1, f);
    
    // 2. Salva o bloco de dados contíguo dos jogadores
    fwrite(pl->list, sizeof(Player), pl->count, f);

    fclose(f);
    printf("Dados de %d jogadores salvos.\n", pl->count);
}

// busca o plaeyr
void login_user(PlayerList *pl, Player **current_player_ptr) {
    char input_name[MAX_NAME_LEN];
    Player *found_player = NULL;

    printf("\n--- Login de Jogador ---\n");
    printf("Digite seu nome de usuario (max %d caracteres): ", MAX_NAME_LEN - 1);
    
    // Leitura segura do nome de usuário
    if (scanf("%49s", input_name) != 1) {
        printf("Erro de leitura.\n");
        return; 
    }
    // Limpa o buffer de entrada
    while (getchar() != '\n'); 

    found_player = find_player(pl, input_name);

    if (found_player != NULL) {
        printf("\nBem-vindo de volta, %s! Seu recorde atual e: %d dias.\n", 
               found_player->username, found_player->best_score);
        *current_player_ptr = found_player;
    } else {
        // Criar novo jogador
        if (pl->count < MAX_PLAYERS) {
            
            // Cria novo jogador diretamente na lista
            Player *new_player = &(pl->list[pl->count]);
            strncpy(new_player->username, input_name, MAX_NAME_LEN - 1);
            new_player->username[MAX_NAME_LEN - 1] = '\0';
            new_player->best_score = 0;

            *current_player_ptr = new_player;
            pl->count++;

            printf("\nNovo jogador %s criado com sucesso! Recorde inicializado em 0.\n", input_name);
        } else {
            printf("\nERRO: Limite de jogadores atingido (%d). Nao foi possivel criar novo usuario.\n", MAX_PLAYERS);
        }
    }
}

// Atualiza a maior pontuação 
void update_score(Player *player, int current_game_day) {
    if (player == NULL) return;
    
    // O score é o dia final
    if (current_game_day > player->best_score) {
        printf("\n!!! NOVO RECORDE PESSOAL !!! De %d para %d dias!\n", 
               player->best_score, current_game_day);
        player->best_score = current_game_day;
    } else {
        printf("\nPontuacao da partida: %d dias. Recorde atual: %d dias.\n", 
               current_game_day, player->best_score);
    }
}