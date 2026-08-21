//ARTHUR CARRIJO WILLER - MATRICULA: 261040705

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nome[50];
    int fase_max;
} RegistrarRank;

void limpar_tela(){ //limpa a tela 
    #ifdef _WIN32
        system("cls");
    #else
        system("clear"); 
    #endif
}

void start(char nome[]){ //recebe o nome do jogador 
    limpar_tela();

    printf("==================================================\n");
    printf("      BEM VINDO AO BUS SPACE - Arthur Willer      \n");
    printf("==================================================\n\n");

    printf("Digite o seu nickname: ");
    fgets(nome, 50, stdin);

    nome[strcspn(nome, "\n")] = '\0';
}


int menu(){ //printa o menu e lê a opcao
    int opcao;
    do{
        limpar_tela();

        printf("==================================================\n");
        printf("                    BUS SPACE                     \n");
        printf("==================================================\n\n");

        printf("1 - Jogar\n");
        printf("2 - Configuracoes\n");
        printf("3 - Instrucoes\n");
        printf("4 - Ranking\n");
        printf("5 - Sair\n\n");
        
        printf("Digite a opcao desejada: ");
        scanf("%d", &opcao);
    } while(opcao >= 6 || opcao <= 0);

    return opcao;
}

int passou_de_fase(){ //pergunta se o player deseja continuar, se n, retorna 0, se sim retorna 1
    printf("\n\n");
    printf("=======================================================\n");
    printf("VOCE PASSOU DE FASE - DESEJA CONTINUAR?(Y/n)\n");
    printf("=======================================================\n\n");
    
    char continuar;
    do{scanf(" %c", &continuar);
    } while(continuar != 'Y' && continuar != 'y' && continuar != 'N' && continuar != 'n');

    if(continuar == 'N' || continuar == 'n'){
        return 0;
    }
    return 1;
}

void vitoria(char nome[], int* pontuacao_max){ //mostra na tela que o jogador venceu e salva o nome do jogador
    FILE* fdrank;
    fdrank = fopen("ranking.bin", "ab");
    if (fdrank == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    RegistrarRank registro;
    registro.fase_max = *pontuacao_max; //struct recebe fase maxima
    strcpy(registro.nome, nome); //copia o nome para a struct

    fwrite(&registro, sizeof(RegistrarRank), 1, fdrank);
    fclose(fdrank);
    
    printf("\n\n");
    printf("=======================================================\n");
    printf("       BUS SPACE ---------------- VOCE VENCEU!!!       \n");
    printf("=======================================================\n\n");
    printf("PRESSIONE ENTER PARA VOLTAR PARA O MENU");

    getchar();
    getchar();
}

void derrota(char nome[], int* pontuacao_max){
    FILE* fdrank;
    fdrank = fopen("ranking.bin", "ab");
    if (fdrank == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    RegistrarRank registro;
    registro.fase_max = *pontuacao_max; //struct recebe fase maxima
    strcpy(registro.nome, nome); //copia o nome para a struct

    fwrite(&registro, sizeof(RegistrarRank), 1, fdrank);
    fclose(fdrank);
    
    printf("\n\n");
    printf("=======================================================\n");
    printf("     SUA FILA LOTOU! --------------- DERROTA!          \n");
    printf("=======================================================\n\n");
    printf("PRESSIONE ENTER PARA VOLTAR PARA O MENU");

    getchar();
    getchar();
}

void ler_mapa(FILE* fd, int linhas, char mapa[linhas][11]){ //lê a o mapa, uma string por linha
    for(int i = 0; i < linhas; i++){
        fscanf(fd, "%s", mapa[i]);
    }
}

int pode_se_mover(int linha, int coluna, int linhas, char mapa[linhas][11]){//testa se o caracter pode se mover
    if(linha == 1) //se estiver na primeira linha
        return 1;
    if(mapa[linha-2][coluna-1] == ' ') //se tiver espaço na linha de cima
        return 1;
    if(mapa[linha-1][coluna-2] == ' ' || mapa[linha-1][coluna] == ' ') //se tiver espaço dos lados
        return 1;
    if(linha < linhas && mapa[linha][coluna-1] == ' ') //se tiver espaço em baixo
        return 1;
    return 0;
}

void print_fase(int linhas, char mapa[linhas][11], int onibus_atual, 
    char ordem_onibus[], char fila[], char passageiros[], int* pontuacao_max){//printa a fase no terminal
    
    limpar_tela();

    printf("---BUS SPACE---\n");
    printf("Pontos: %d\n\n", *pontuacao_max);
    printf("+----o--------o----+\n");
    printf("|  -    -    -     |-+\n");
    printf("| |%c   |%c   |%c     |%c|\n", passageiros[0], passageiros[1], passageiros[2], ordem_onibus[onibus_atual]);
    printf("|  -    -    -     |-+\n");
    printf("+----o---==---o----+\n\n");

    printf("     %c %c %c %c %c      \n\n", fila[0], fila[1], fila[2], fila[3], fila[4]);

    for(int i = 0; i < linhas; i++){
        printf("    %d%s\n", i+1, mapa[i]);
    }
    printf("     12345678910\n");
}

int fase(int n_onibus, int linhas, int colunas, char mapa[linhas][11], char ordem_onibus[], int* pontuacao_max){//roda a fase
    int onibus_atual = 0, passageiro_atual = 0, fila_atual = 0;
    char caracter_selecionado;
    int passou_fase = 0;
    int linha, coluna;
    char fila[5] = {'_', '_', '_', '_', '_'};
    char passageiros[3] = {' ', ' ', ' '};
    print_fase(linhas, mapa, onibus_atual, ordem_onibus, fila, passageiros, pontuacao_max);
    
    while(1){
        printf("Informe a linha e a coluna para embarcar no onibus: ");
        scanf("%d %d", &linha, &coluna);
        int achou = 0;
        
        for(int i = 0; i < 5 && achou == 0; i++){ //pega a posicao da fila atual
            if(fila[i] == '_'){
                fila_atual = i;
                achou = 1;
            }
        }
        caracter_selecionado = mapa[linha-1][coluna-1]; //marca o caracter selecionado

        if(caracter_selecionado != '_' && linha <= linhas && coluna <= 10 && linha > 0 && coluna > 0){ //se for selecionado um caracter valido
            if(caracter_selecionado != ' '){
                if(pode_se_mover(linha, coluna, linhas, mapa)){
                    if(caracter_selecionado == ordem_onibus[onibus_atual]){ //caracter pro onibus
                        passageiros[passageiro_atual] = caracter_selecionado;
                        mapa[linha-1][coluna-1] = ' ';
                        passageiro_atual++;
                    }
                    else if(fila_atual < 4){ //caracter pra fila
                        fila[fila_atual] = caracter_selecionado;
                        mapa[linha-1][coluna-1] = ' ';
                        fila_atual++;
                    }
                    else{ //derrota (fila cheia)    
                        fila[fila_atual] = caracter_selecionado;
                        mapa[linha-1][coluna-1] = ' ';
                        print_fase(linhas, mapa, onibus_atual, ordem_onibus, fila, passageiros, pontuacao_max);
                        return 0;
                    }
                }
                else{
                    printf("\nCaracter bloqueado! PRESSIONE ENTER PARA CONTINUAR ");
                    getchar();
                    getchar();
                }
            }
            else{
                printf("\nCaracter ja foi movido! PRESSIONE ENTER PARA CONTINUAR ");
                getchar();
                getchar();
            }
        }
        else{
            printf("\nPosicao invalida! PRESSIONE ENTER PARA CONTINUAR ");
            getchar();
            getchar();
        }

        while(passageiro_atual == 3 && onibus_atual < n_onibus){ //reinicia tudo e chama o proximo onibus
            onibus_atual++; //onibus atual passa pro proximo  
            *pontuacao_max += 15; //jogador ganha 15 pontos

            passageiro_atual = 0;
            passageiros[0] = ' ', passageiros[1] = ' ', passageiros[2] = ' ';
            if(onibus_atual < n_onibus){
                
                for(int i = 0; i < 5; i++){ //loop pra colocar todos q tao na fila no onibus
                    if(fila[i] == ordem_onibus[onibus_atual] && passageiro_atual < 3){
                        passageiros[passageiro_atual] = fila[i];
                        passageiro_atual++;
                        fila[i] = '_'; 
                    }
                }

                for (int i = 0; i < 4; i++) { //organizar a fila
                    if (fila[i] == '_') {
                        for (int j = i + 1; j < 5; j++) {
                            if (fila[j] != '_') {
                                fila[i] = fila[j];
                                fila[j] = '_';
                                break;
                            }
                        }
                    }
                }

            }
        }
        print_fase(linhas, mapa, onibus_atual, ordem_onibus, fila, passageiros, pontuacao_max);   
        
        if(onibus_atual == n_onibus){ //vitoria (encheu todos os onibus)
            onibus_atual = n_onibus - 1;
            *pontuacao_max += 100;
            passageiros[0] = ordem_onibus[onibus_atual], passageiros[1] = ordem_onibus[onibus_atual], passageiros[2] = ordem_onibus[onibus_atual];
            print_fase(linhas, mapa, onibus_atual, ordem_onibus, fila, passageiros, pontuacao_max);
            return 1;
        }
    }
}

void jogo(char nome_do_jogador[]){ //le e faz o controle do jogo, em todas fases
    char finalizacao;
    int pontuacao_max = 0;
    
    //================================//
    FILE* fd;
    fd = fopen("entrada.txt", "r");
    if (fd == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }
    //abre o arquivo de entrada em fd//
    
    do{ //lê as informações do documento de texto
        int n_onibus, linhas, colunas, inutil;
        if(fscanf(fd, "%d %d %d %d", &n_onibus, &linhas, &colunas, &inutil) == EOF){
            break;
        } //recebe parametros

        char mapa[linhas][11];
        char ordem_onibus[10];

        ler_mapa(fd, linhas, mapa);

        fscanf(fd, "%s", ordem_onibus);
        fscanf(fd, " %c", &finalizacao);

        inutil = fase(n_onibus, linhas, colunas, mapa, ordem_onibus, &pontuacao_max);
        
        if(!inutil){
            derrota(nome_do_jogador, &pontuacao_max);
            break;
        }
        else if(inutil && finalizacao == 'F'){
            if(!passou_de_fase()){ //se retornar 0
                FILE* fdrank;
                fdrank = fopen("ranking.bin", "ab");
                if (fdrank == NULL) {
                    printf("Erro ao abrir o arquivo!\n");
                    return;
                }

                RegistrarRank registro;
                registro.fase_max = pontuacao_max; //struct recebe fase maxima
                strcpy(registro.nome, nome_do_jogador); //copia o nome para a struct

                fwrite(&registro, sizeof(RegistrarRank), 1, fdrank);
                fclose(fdrank);
                break;
            }
        }
        else{
            vitoria(nome_do_jogador, &pontuacao_max);
        }
        
    } while(finalizacao == 'F');

    fclose(fd);
}

void instrucoes(){//mostra as instrucoes do jogo
    limpar_tela();

    printf("    BUS SPACE - COMO JOGAR\n");
    printf("-----------------------------\n\n");
    printf("1. Ao selecionar a opcao JOGAR voce inicia o jogo.\n");
    printf("2. No topo da tela aparecera o onibus esperando os passageiros, o caracter na cabine de motorista demonstra qual é o tipo do onibus.\n");
    printf("3. Na parte inferior da tela aparecera a parada com todos os passageiros, cada passageiro eh representado por um caracter.\n");
    printf("4. O objetivo eh limpar a parada de onibus sem lotar a fila, que se localiza entre o onibus e a parada.\n");
    printf("5. Cada rodada, voce deve selecionar um passageiro que tem um caminho livre para chegar ao onibus.\n");
    printf("6. Se esse caracter corresponder ao tipo do onibus na tela, ele entra.\n");
    printf("7. Caso o contrario ele entra na fila, a qual tem 5 lugares.\n");
    printf("8. Cada onibus possui 3 lugares, voce deve colocar 3 passageiros que correspondam com o caracter do motorista para lotar o onibus.\n");
    printf("9. Se voce lotar um onibus voce chama o proximo, caso algum caracter. na fila corresponder ao proximo onibus, ele automaticamente entrara\n");
    printf("10. Se voce passar todas as fases, voce VENCE. Se a fila lotar antes de voce vencer todas as fases, voce PERDE.\n");
    printf("11. Cada onibus lotado confere ao jogador 15 pontos, cada fase completa, confere 100.\n\n");
    printf("----------BOA SORTE----------\n\n");
    
    printf("    BUS SPACE - RANKING\n");
    printf("-----------------------------\n\n");
    printf("1. Apos sair de um jogo, perdendo, vencendo ou decidindo parar de jogar, os seus pontos sao salvos no ranking.\n");
    printf("2. Para acessar o ranking, selecione a opcao 4 no menu principal.\n");
    printf("3. Para reiniciar o ranking, selecione a opcao 1 no meu de configuracoes.\n\n");

    printf("PRESSIONE ENTER PARA CONTINAR");
    getchar();
    getchar();
}

void mostrar_ranking(){
    limpar_tela();

    FILE* fdrank;
    fdrank = fopen("ranking.bin", "rb");
    if (fdrank == NULL) {
        printf("----------------------------------------------------\n");
        printf("               RANKING - BUS SPACE               \n");
        printf("----------------------------------------------------\n\n");
        printf("Nenhum Ranking registrado ainda!\n\n");
        printf("PRESSIONE ENTER PARA VOLTAR");

        getchar();
        getchar();
        return;
    }
        
    RegistrarRank registro[999];
        
    int posicao = 1;
        printf("----------------------------------------------------\n");        
        printf("               RANKING - BUS SPACE               \n");
        printf("----------------------------------------------------\n\n");
        printf("       %-25s | %s\n", "NOME DO JOGADOR", "PONTUACAO ATINGIDA");
        printf("       --------------------------|----------------------\n");
        
    int i = 0;
    while(fread(&registro[i], sizeof(RegistrarRank), 1, fdrank) == 1){
        registro[i].nome[strcspn(registro[i].nome, "\n")] = '\0';
        i++;
    }
    fclose(fdrank);

    for(int j = 0; j < i-1; j++){
        for(int k = 0; k < i - j - 1; k++){
            if(registro[k].fase_max < registro[k+1].fase_max){
                RegistrarRank temp = registro[k];
                registro[k] = registro[k+1];
                registro[k+1] = temp;
            }
        }
    }

    for(int j = 0; j < i; j++){
        printf("    %2d. %-25s| %d\n", j+1, registro[j].nome, registro[j].fase_max);
    }

    printf("\n=======================================================\n");
    printf("PRESSIONE ENTER PARA VOLTAR PARA O MENU");

    getchar();
    getchar();
}

void limpar_rank(){
    limpar_tela();
    char certeza;
    printf("  BUS SPACE - CONFIGURACOES  \n");
    printf("-----------------------------\n\n");

    printf("Tem certeza que deseja limpar o rank?(Y/n)\n");
    do{
        scanf(" %c", &certeza);
    }while(certeza != 'Y' && certeza != 'y' && certeza != 'N' && certeza != 'n');

    if(certeza == 'Y' || certeza == 'y'){
        FILE* fd;
        fd = fopen("ranking.bin", "wb");

        if(fd != NULL){
            limpar_tela();
            
            printf("  BUS SPACE - CONFIGURACOES  \n");
            printf("-----------------------------\n\n");

            printf("RANKING DELETADO COM SUCESSO\n");
            printf("PRESSIONE ENTER PARA RETORNAR");
            getchar();
            getchar();
        }
        else{
            limpar_tela();
            
            printf("  BUS SPACE - CONFIGURACOES  \n");
            printf("-----------------------------\n\n");

            printf("Falha ao deletar rank\n");
            printf("PRESSIONE ENTER PARA RETORNAR");
            getchar();
            getchar();
        }
    }
    return;
}

void configuracoes(char nome_jogador[]){
    limpar_tela();
    int opcao_conf;
    do{
        limpar_tela();
        printf("  BUS SPACE - CONFIGURACOES  \n");
        printf("-----------------------------\n\n");
    
        printf("1 - Limpar Ranking\n");
        printf("2 - Modo Dificuldade\n");
        printf("3 - Editor de Fases\n");
        printf("4 - Voltar ao menu\n\n");

        printf("Digite a opcao desejada: ");
        scanf("%d", &opcao_conf);

        if(opcao_conf == 1){
            limpar_rank();
        }
    } while(opcao_conf != 4);
}



int main(){
    char nome_jogador[50];
    start(nome_jogador); //recebe o nome do jogador

    int opcao;
    do{
        opcao = menu(); //roda o menu principal e seleciona a opção
        
        if(opcao < 5 && opcao > 0){
            if(opcao == 1){
                jogo(nome_jogador);
            }
            else if(opcao == 2){
                configuracoes(nome_jogador);
            }
            else if(opcao == 3){
                instrucoes();
            }
            else if(opcao == 4){
                mostrar_ranking();
            }
        }

    } while(opcao != 5); //enquanto a opcao nao é 5, roda o jogo
    
    limpar_tela();
    return 0;
}