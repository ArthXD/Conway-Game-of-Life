#include "conway_logic.h"
#include "data_manager.h"
#include "player.h"
#include <stdlib.h> 
#include <stdio.h>
#include <time.h>
#include <Windows.h>

   
void clear_screen(){
    system("cls");
    //printf("\033[2J\033[H")
    //caso esteja utilizando linux, utilizar o comando comentado
}

void fill_grid_diagonal(Grid grid, int height, int width){
        int auxcol = width-1;
	for (size_t i = 0; i < height; i++) {
            for(size_t j = 0; j < width; j++) {
            	grid[i][j] = DEAD;
        	}
    	}

	for (size_t i = 0; i < height; i++){
            for(size_t j = 0; j < width; j++){
		if(i == j){
		    grid[i][j] = ALIVE;
		    grid[i][auxcol]=ALIVE;
		    auxcol--; 
            }         
        }
    }
}


void fill_grid_auto(Grid grid, int height, int width){
        for (size_t i = 0; i < height; i++){
            for(size_t j = 0; j < width; j++){
                if(rand()%2 == 0)
                    grid[i][j] = DEAD;
                else
                    grid[i][j] = ALIVE;
            }
        }
    }

void select_map(int choice, int *height,int *width){
    int aux_height, aux_width;
    
    switch (choice) {
    case 1:
        *height = 5;
        *width = 5;
        break;
    case 2:
        *height = 10;
        *width = 10;
        break;
    case 3:
        *height = 20;
        *width = 20;
        break;
    case 4:// Validação da Altura
        while (1) {
            printf("Digite a Altura desejada (min 5, max 50): ");
            if (scanf("%d", &aux_height) != 1 || aux_height < 5 || aux_height > 50) {
                while (getchar() != '\n');
                printf("Entrada invalida. A altura deve ser entre 5 e 50.\n");
                continue;
            }
            while (getchar() != '\n');
            break;
        }
        // Validação da Largura
        while (1) {
            printf("Digite a Largura desejada (min 5, max 50): ");
            if (scanf("%d", &aux_width) != 1 || aux_width < 5 || aux_width > 50) {
                while (getchar() != '\n');
                printf("Entrada invalida. A largura deve ser entre 5 e 50.\n");
                continue;
            }
            while (getchar() != '\n');
            break;
        }
        *height=aux_height;
        *width = aux_width;
        break; 
}
printf("\nGrade definida para %dx%d.\n", *height, *width);


}

void print_grid(Grid grid, int height, int width, int day){
    int cells_alive=0;
    // static int day;
    // day++;
    printf("\n\n");
        for (size_t i = 0; i < height; i++){
            for(size_t j = 0; j < width; j++){
                if(grid[i][j] == ALIVE){
                printf("# ");
                cells_alive++;
                }
                else
                printf(". ");
            }
            printf("\n");
        }
        printf("\nDay: %d\n",day);
        printf("Alive cells: %d\n",cells_alive);
    }

void print_previous_grid(Grid grid, int height, int width, int day){
        int cells_alive=0;
    // static int day;
    // day++;
    printf("\n\n");
        for (size_t i = 0; i < height; i++){
            for(size_t j = 0; j < width; j++){
                if(grid[i][j] == ALIVE){
                printf("# ");
                cells_alive++;
                }
                else
                printf(". ");
            }
            printf("\n");
        }
        printf("\nDay: %d\n",day-1);
        printf("Alive cells: %d\n",cells_alive);
    }

void copy_grid(Grid grid, Grid clone, int height, int width){
    for (size_t i = 0; i < height; i++){
            for(size_t j = 0; j < width; j++){
                clone[i][j]=grid[i][j];
            }
    }
}

int count_neighbors(size_t row, size_t col, Grid grid, int height, int width){
    int neighbors=0;
    size_t lowest_row=row, highest_row=row;
    size_t lowest_col=col, highest_col=col;
    //não é primeira linha
    if (row >0){
        lowest_row= row-1;
    }
    //ao é ultima linha
    if (row < (height-1)){
        highest_row= row+1;
    }
    //nao e primeira coluna
    if (col >0){
        lowest_col= col-1;
    }
    //nao e ultima coluna
    if (col < (width-1)){
        highest_col= col+1;
    }
    for (size_t i =lowest_row; i<= highest_row; i++){
        for (size_t j=lowest_col; j<= highest_col; j++){
            if ((i==row)&&(j==col)){
                continue; //nao contar a propria celula
            }
            neighbors+= grid[i][j];
        }
    }

    return neighbors;
}

int check_alive(Grid grid, int height, int width){
    for(size_t i=0; i<height; i++){
        for(size_t j=0; j<width; j++){
            if(grid[i][j] == ALIVE)
            return 1;
        }
    }
    return 0;
}

void update_grid(Grid newgrid,Grid next_day, int height, int width){
    
    int neighbors;
    for (size_t i = 0; i < height; i++){
            for(size_t j=0; j<width; j++){
                neighbors = count_neighbors(i, j, newgrid, height, width);
                switch(neighbors){
                    case 0:
                    case 1: //underpopulation
                        next_day[i][j]= DEAD;
                        break;
                    case 2: //stay status
                        next_day[i][j]= newgrid[i][j];
                        break;
                    case 3: //becomes alive
                        next_day[i][j]= ALIVE;
                        break;
                    default://overpopulation
                        next_day[i][j]= DEAD;
                        break;
                }
            }
        } 
}

void fill_grid_manual(Grid grid, int height, int width){
    int row, col;
    //consertar o erro da vaiavel estática
    printf("\n--- Configuração Manual (Grid %dx%d) ---\n", height, width);
    printf("Digite as coordenadas (Linha Coluna) das celulas vivas.\n");
    printf("Exemplo: 0 0\n");
    printf("Digite -1 -1 para finalizar.\n\n");

    for (size_t i = 0; i < height; i++) {
        for(size_t j = 0; j < width; j++) {
            grid[i][j] = DEAD;
        }
    }

    while(1){
        printf("Coordenadas('linha' 'coluna'): ");
        if (scanf("%d %d",&row, &col) !=2){
            while (getchar() != '\n');//anti buffer overflow
            printf("Entrada invalida, por favor digite dois numeros.\n");
            continue;         
        }
        if(row == -1 && col == -1)
            break;

        if(row>=0 && row<height && col>=0 && col<width){
            grid[row][col] = ALIVE;
           // clear_screen();
            print_grid(grid, height, width, 0);
            printf("Celula (%d,%d) posicionada. Continue ou digite '-1 -1'\n", row, col);
        }
        else
            printf("voce ultrapassou o limite do mapa :(, tente de novo\n");
    }
}

Grid create_grid (int height, int width){
    Status *data = (Status*)malloc(height * width * sizeof(Status));
    if (data == NULL){
        perror("Erro ao alocar bloco de dados");
        exit(EXIT_FAILURE);
    }
    Grid grid = (Status**)malloc(height * sizeof(Status*));
    if (grid == NULL){
        perror("Erro ao alocar array de ponteiros");
        free(data);
        exit(EXIT_FAILURE);
    }

    for(int i = 0; i<height; i++){
         grid[i] = data + i * width;//cálculo para acessar a próxima linha (matriz contígua)
        //  if(grid[i] == NULL){
        //     perror("Erro ao alocar colunas");
        //     exit(EXIT_FAILURE);
        //  }
    }
    return grid;
}

void destroy_grid(Grid grid, int height){
    if(grid==NULL) return;

    free(grid[0]);//libera o bloco de dados contíguo
    free(grid);//libera as linhas
}

void run_main_menu(Grid newgrid, Grid next_day, int height, int width, PlayerList *pl, Player *current_player){
    
    // Informa o jogador logado
    if (current_player != NULL) {
        printf("\nUsuario Logado: %s | Recorde: %d dias.\n", current_player->username, current_player->best_score);
    }

    while(1){
    int choice = 0; 
    int day = 1;
    int next=1;
    clear_screen();
    printf("\n--- MENU PRINCIPAL (%dx%d) ---\n", height, width);
    printf("1. Geracao Aleatoria\n");
    printf("2. Configuracao Manual\n");
    printf("3. Carregar Mapa Salvo (replay)\n"); 
    printf("4. Exibir Pontuacao\n");
    printf("5. Sair e Liberar Memoria\n");
    printf("6. diagonal\n");
    printf("Escolha uma opcao: ");

    while(1){
        if(scanf("%d", &choice)!= 1){
            while (getchar() != '\n');
            printf("Opçao invalida. Tente novamente: ");
            continue;}
        if(choice < 1 || choice > 6){
            while (getchar() != '\n');
            printf("Opçao invalida. Escolha entre 1 e 5: ");
            continue;
        }
        while (getchar() != '\n');
        break;
    }
    int final_day_game = 0;
    switch(choice) {
        case 1: // Geração Aleatória
            fill_grid_auto(newgrid, height, width);
            printf("\nSalvando estado inicial do mapa (seed_replay.bin)...\n");
            save_map_state(newgrid, height, width, "seed_replay.bin");
            break;
            
        case 2: // Configuração Manual
            fill_grid_manual(newgrid, height, width);
            printf("\nSalvando estado inicial do mapa (seed_replay.bin)...\n");
            save_map_state(newgrid, height, width, "seed_replay.bin");
            break;

        case 3: //REPLAU  
               { int loaded_h = 0;
                int loaded_w = 0;
                Grid loaded_grid;
                Grid loaded_buffer;

                printf("\nCarregando mapa de 'seed_replay.bin'...\n");
                
                // carrega o mapa 
                loaded_grid = load_map_state(&loaded_h, &loaded_w, "seed_replay.bin");
                
                if (loaded_grid == NULL) {
                    printf("Falha ao carregar o mapa. Arquivo nao encontrado ou corrompido.\n");
                    break;
                }
                
                // 2. Aloca o buffer (next_day) para o mapa carregado
                loaded_buffer = create_grid(loaded_h, loaded_w);
                
                if (loaded_buffer == NULL) {
                    printf("Erro ao alocar buffer para replay.\n");
                    destroy_grid(loaded_grid, loaded_h);
                    break;
                }

                printf("Mapa %dx%d carregado com sucesso!\n", loaded_h, loaded_w);
                
                // 3. Inicia o Replay
                start_replay(loaded_grid, loaded_buffer, loaded_h, loaded_w, final_day_game);
                
                // 4. LIBERAÇÃO DE MEMÓRIA DO REPLAY
                destroy_grid(loaded_grid, loaded_h);
                destroy_grid(loaded_buffer, loaded_h);
            }
            break;

        case 4: // Exibir Pontuação
            printf("\n--- Recorde de %s: %d dias ---\n", current_player ? current_player->username : "Visitante", current_player ? current_player->best_score : 0);
            printf("Pressione ENTER para continuar.\n");
            while (getchar() != '\n'); 
            getchar();
            continue;
            
            
        case 5: // Sair
            printf("Saindo do Jogo...\n");
            return;

	case 6:
	    fill_grid_diagonal(newgrid, height, width);
	    break;


            
        default:
            printf("Opção inválida\n");
            return; 
    }
    
    printf("\nIniciando Simulação (Pressione Ctrl+C para parar a qualquer momento).\n");
    
   
    while (check_alive(newgrid, height, width) && next){
        
        clear_screen();
        if(day>1)
            print_previous_grid(newgrid, height, width, day);
            update_grid(newgrid, next_day, height, width);
            copy_grid(next_day, newgrid, height, width);
            print_grid(newgrid, height, width, day);
            Sleep(2000);


            if(day%5 == 0){
                printf("Press 1 to continue or 0 to finish\n");
            if(scanf("%d", &next) != 1) {
                next = 0; 
            }
            while (getchar() != '\n');
            }
            final_day_game = day; // Captura o dia finaday++;
        day++;
    }
    if (current_player != NULL) {
        update_score(current_player, final_day_game);
    }

    printf("Pressione ENTER para retornar ao Menu Principal.\n");
    while (getchar() != '\n');
    getchar();

}
    // getchar();
    
}


void start_replay(Grid current_grid, Grid buffer_grid, int height, int width, int day_limit) {
    int day = 1;
    
    printf("\n--- INICIANDO REPLAY (%dx%d) ---\n", height, width);
    printf("Limite de dias: %d. Pressione Ctrl+C para parar.\n", day_limit);
    
    // O replay roda até o limite de dias ser atingido.
    while (check_alive(current_grid, height, width)) {
        
        // LIMITADOR DE DIAS DO REPLAY (Verifica se ultrapassou o dia limite)
        if (day_limit > 0 && day > day_limit) {
            printf("\nReplay finalizado automaticamente. Limite de %d dias atingido.\n", day_limit);
            break;
        }

        clear_screen();
        
        update_grid(current_grid, buffer_grid, height, width);
        copy_grid(buffer_grid, current_grid, height, width);
        
        print_grid(current_grid, height, width, day);
        Sleep(2000); // Replay rápido
        
        day++;
    }
    
    printf("\nREPLAY FINALIZADO. Pressione ENTER para continuar.\n");
    while (getchar() != '\n');
    getchar();
}

int compare_grids(Grid grid1, Grid grid2, int height, int width) {
    
    // Percorre cada linha
    for (int i = 0; i < height; i++) {
        // Percorre cada coluna
        for (int j = 0; j < width; j++) {
            
            // Se o status da célula for diferente, as grades NÃO são iguais
            if (grid1[i][j] != grid2[i][j]) {
                return 1; // Diferentes
            }
        }
    }

    return 0; // Idênticas
}
