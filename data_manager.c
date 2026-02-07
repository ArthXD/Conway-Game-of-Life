#include "data_manager.h"
#include "player.h"
#include"conway_logic.h"
#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>

void save_map_state(Grid grid, int h, int w, const char* filename) {
    FILE *f = fopen(filename, "wb"); // Abrir em modo binário de escrita
    if (f == NULL) {
        perror("Erro ao abrir arquivo para salvar mapa");
        return;
    }

    // 1. Salvar Altura e Largura (Metadados)
    fwrite(&h, sizeof(int), 1, f);
    fwrite(&w, sizeof(int), 1, f);

    // 2. Salvar o Bloco de Dados Contíguo (O Grid em si)
    // grid[0] aponta para o bloco inteiro de h * w células.
    fwrite(grid[0], sizeof(Status), h * w, f); 

    fclose(f);
}

Grid load_map_state(int *h, int *w, const char* filename) {

    FILE *f = fopen(filename, "rb"); // Abrir em modo binário de leitura
    if (f == NULL) {
        perror("Erro ao abrir arquivo para carregar mapa");
        return NULL;
    }

    // 1. Ler Altura e Largura (Metadados)
    if (fread(h, sizeof(int), 1, f) != 1 || 
        fread(w, sizeof(int), 1, f) != 1) {
        
        fprintf(stderr, "Erro ao ler metadados (altura/largura) do arquivo %s.\n", filename);
        fclose(f);
        return NULL;
    }
    
    // 2. Alocar a memória para o novo Grid usando os novos h e w
    Grid loaded_grid = create_grid(*h, *w);
    
    if (loaded_grid == NULL) {
        fprintf(stderr, "Erro ao alocar memoria para grid carregado.\n");
        fclose(f);
        return NULL;
    }

    // 3. Ler o Bloco de Dados Contíguo do arquivo
    // Como a memória é contígua, o bloco começa em loaded_grid[0].
    size_t total_cells = (size_t)(*h) * (*w);
    size_t items_read = fread(loaded_grid[0], sizeof(Status), total_cells, f); 
    
    if (items_read != total_cells) {
        fprintf(stderr, "Aviso: Apenas %zu de %zu celulas lidas do arquivo.\n", items_read, total_cells);
        // O código continua, mas o Grid pode estar incompleto.
    }
    
    fclose(f);
    return loaded_grid;
}

