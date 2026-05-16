#include <stdio.h>
#include <stdlib.h>

typedef struct nodo {
    float dado;
    int lin, col;
    struct nodo *prox;
} Matriz_Esparsa;

typedef struct {
    int id;
    int linhas;
    int colunas;
    Matriz_Esparsa *inicio;
} Matriz;

typedef struct nodo_matriz {
    Matriz matriz;
    struct nodo_matriz *prox;
} Nodo_Matriz;

/* Prototipos das funcoes auxiliares de leitura */
void limpar_buffer(void);
int ler_inteiro_positivo(const char *mensagem);
int ler_inteiro(const char *mensagem);
float ler_float(const char *mensagem);

/* Prototipos das funcoes da lista encadeada interna da matriz esparsa */
Matriz_Esparsa *alocar_nodo(float dado, int lin, int col);
Matriz_Esparsa *inserir_nodo(Matriz_Esparsa *lista, float dado, int lin, int col);
float buscar_dado(Matriz_Esparsa *lista, int lin, int col);
void liberar_lista(Matriz_Esparsa *lista);

/* Prototipos das funcoes de matriz esparsa */
Matriz criar_matriz_vazia(int id, int linhas, int colunas);
Matriz ler_matriz(int id, int linhas, int colunas);
Matriz somar_matrizes(Matriz primeira, Matriz segunda, int id_resultado);
Matriz subtrair_matrizes(Matriz primeira, Matriz segunda, int id_resultado);
Matriz multiplicar_matrizes(Matriz primeira, Matriz segunda, int id_resultado);
Matriz transpor_matriz(Matriz matriz, int id_resultado);
void imprimir_matriz(Matriz matriz);
void imprimir_diagonal_principal(Matriz matriz);
void liberar_matriz(Matriz *matriz);

/* Prototipos das funcoes da lista externa de matrizes */
Nodo_Matriz *alocar_nodo_matriz(Matriz matriz);
Nodo_Matriz *inserir_matriz(Nodo_Matriz *catalogo, Matriz matriz);
Matriz *buscar_matriz_por_id(Nodo_Matriz *catalogo, int id);
Matriz *selecionar_matriz(Nodo_Matriz *catalogo, const char *mensagem);
void listar_matrizes(Nodo_Matriz *catalogo);
void liberar_catalogo(Nodo_Matriz *catalogo);

int main(void) {
    Nodo_Matriz *catalogo = NULL;
    int proximo_id = 1;
    int opcao;

    printf("=== TRABALHO PRATICO - MATRIZ ESPARSA COM LISTA ENCADEADA ===\n\n");

    printf("Cadastro inicial da matriz M%d\n", proximo_id);
    int linhas = ler_inteiro_positivo("Informe o numero de linhas: ");
    int colunas = ler_inteiro_positivo("Informe o numero de colunas: ");
    Matriz matriz = ler_matriz(proximo_id, linhas, colunas);
    catalogo = inserir_matriz(catalogo, matriz);
    proximo_id++;

    printf("\nCadastro inicial da matriz M%d\n", proximo_id);
    linhas = ler_inteiro_positivo("Informe o numero de linhas: ");
    colunas = ler_inteiro_positivo("Informe o numero de colunas: ");
    matriz = ler_matriz(proximo_id, linhas, colunas);
    catalogo = inserir_matriz(catalogo, matriz);
    proximo_id++;

    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1 - Listar matrizes cadastradas\n");
        printf("2 - Imprimir uma matriz\n");
        printf("3 - Ler uma nova matriz\n");
        printf("4 - Somar duas matrizes\n");
        printf("5 - Subtrair duas matrizes\n");
        printf("6 - Multiplicar duas matrizes\n");
        printf("7 - Gerar matriz transposta\n");
        printf("8 - Imprimir diagonal principal\n");
        printf("0 - Sair\n");

        opcao = ler_inteiro("\nEscolha uma opcao: ");

        switch (opcao) {
            case 1:
                listar_matrizes(catalogo);
                break;

            case 2: {
                Matriz *escolhida = selecionar_matriz(catalogo, "Informe o ID da matriz que deseja imprimir: ");

                if (escolhida != NULL) {
                    imprimir_matriz(*escolhida);
                }  

                break;
            }

            case 3: {
                printf("\nCadastro da matriz M%d\n", proximo_id);
                linhas = ler_inteiro_positivo("Informe o numero de linhas: ");
                colunas = ler_inteiro_positivo("Informe o numero de colunas: ");

                matriz = ler_matriz(proximo_id, linhas, colunas);
                catalogo = inserir_matriz(catalogo, matriz);

                printf("\nMatriz M%d cadastrada com sucesso.\n", proximo_id);
                proximo_id++;
                break;
            }

            case 4: {
                Matriz *primeira = selecionar_matriz(catalogo, "Informe o ID da primeira matriz: ");
                Matriz *segunda = selecionar_matriz(catalogo, "Informe o ID da segunda matriz: ");

                if (primeira != NULL && segunda != NULL) {
                    if (primeira->linhas != segunda->linhas || primeira->colunas != segunda->colunas) {
                        printf("\nErro: para somar, as matrizes devem ter a mesma dimensao.\n");
                    } else {
                        Matriz resultado = somar_matrizes(*primeira, *segunda, proximo_id);
                        catalogo = inserir_matriz(catalogo, resultado);
                        printf("\nResultado salvo como M%d.\n", proximo_id);
                        imprimir_matriz(resultado);
                        proximo_id++;
                    }
                }

                break;
            }

            case 5: {
                Matriz *primeira = selecionar_matriz(catalogo, "Informe o ID da primeira matriz: ");
                Matriz *segunda = selecionar_matriz(catalogo, "Informe o ID da segunda matriz: ");

                if (primeira != NULL && segunda != NULL) {
                    if (primeira->linhas != segunda->linhas || primeira->colunas != segunda->colunas) {
                        printf("\nErro: para subtrair, as matrizes devem ter a mesma dimensao.\n");
                    } else {
                        Matriz resultado = subtrair_matrizes(*primeira, *segunda, proximo_id);
                        catalogo = inserir_matriz(catalogo, resultado);
                        printf("\nResultado salvo como M%d.\n", proximo_id);
                        imprimir_matriz(resultado);
                        proximo_id++;
                    }
                }

                break;
            }

            case 6: {
                Matriz *primeira = selecionar_matriz(catalogo, "Informe o ID da primeira matriz: ");
                Matriz *segunda = selecionar_matriz(catalogo, "Informe o ID da segunda matriz: ");

                if (primeira != NULL && segunda != NULL) {
                    if (primeira->colunas != segunda->linhas) {
                        printf("\nErro: para multiplicar, o numero de colunas da primeira matriz deve ser igual ao numero de linhas da segunda.\n");
                    } else {
                        Matriz resultado = multiplicar_matrizes(*primeira, *segunda, proximo_id);
                        catalogo = inserir_matriz(catalogo, resultado);
                        printf("\nResultado salvo como M%d.\n", proximo_id);
                        imprimir_matriz(resultado);
                        proximo_id++;
                    }
                }

                break;
            }

            case 7: {
                Matriz *escolhida = selecionar_matriz(catalogo, "Informe o ID da matriz que deseja transpor: ");

                if (escolhida != NULL) {
                    Matriz resultado = transpor_matriz(*escolhida, proximo_id);
                    catalogo = inserir_matriz(catalogo, resultado);
                    printf("\nTransposta salva como M%d.\n", proximo_id);
                    imprimir_matriz(resultado);
                    proximo_id++;
                }

                break;
            }

            case 8: {
                Matriz *escolhida = selecionar_matriz(catalogo, "Informe o ID da matriz: ");

                if (escolhida != NULL) {
                    imprimir_diagonal_principal(*escolhida);
                }

                break;
            }

            case 0:
                printf("\nEncerrando o programa...\n");
                break;

            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                break;
        }

    } while (opcao != 0);

    liberar_catalogo(catalogo);

    return 0;
}

/* Funcoes auxiliares de leitura */

void limpar_buffer(void) {
    int caractere;

    while ((caractere = getchar()) != '\n' && caractere != EOF) {
        /* Apenas descarta os caracteres restantes da entrada. */
    }
}

int ler_inteiro_positivo(const char *mensagem) {
    int valor;
    int leitura_valida;

    do {
        printf("%s", mensagem);
        leitura_valida = scanf("%d", &valor);

        if (leitura_valida != 1) {
            printf("Entrada invalida. Digite um numero inteiro.\n");
            limpar_buffer();
            valor = 0;
        } else if (valor <= 0) {
            printf("Entrada invalida. Digite um numero maior que zero.\n");
        }
    } while (valor <= 0);

    return valor;
}

int ler_inteiro(const char *mensagem) {
    int valor;
    int leitura_valida;

    do {
        printf("%s", mensagem);
        leitura_valida = scanf("%d", &valor);

        if (leitura_valida != 1) {
            printf("Entrada invalida. Digite um numero inteiro.\n");
            limpar_buffer();
        }
    } while (leitura_valida != 1);

    return valor;
}

float ler_float(const char *mensagem) {
    float valor;
    int leitura_valida;

    do {
        printf("%s", mensagem);
        leitura_valida = scanf("%f", &valor);

        if (leitura_valida != 1) {
            printf("Entrada invalida. Digite um numero valido.\n");
            limpar_buffer();
        }
    } while (leitura_valida != 1);

    return valor;
}

/* Funcoes da lista encadeada interna da matriz esparsa */

Matriz_Esparsa *alocar_nodo(float dado, int lin, int col) {
    Matriz_Esparsa *novo = malloc(sizeof(Matriz_Esparsa));

    if (novo == NULL) {
        printf("Erro de alocacao de memoria para nodo da matriz.\n");
        exit(1);
    }

    novo->dado = dado;
    novo->lin = lin;
    novo->col = col;
    novo->prox = NULL;

    return novo;
}

Matriz_Esparsa *inserir_nodo(Matriz_Esparsa *lista, float dado, int lin, int col) {
    Matriz_Esparsa *novo;
    Matriz_Esparsa *aux;

    if (dado == 0.0f) {
        return lista;
    }

    novo = alocar_nodo(dado, lin, col);

    if (lista == NULL) {
        return novo;
    }

    aux = lista;

    while (aux->prox != NULL) {
        aux = aux->prox;
    }

    aux->prox = novo;

    return lista;
}

float buscar_dado(Matriz_Esparsa *lista, int lin, int col) {
    Matriz_Esparsa *aux = lista;

    while (aux != NULL) {
        if (aux->lin == lin && aux->col == col) {
            return aux->dado;
        }

        aux = aux->prox;
    }

    return 0.0f;
}

void liberar_lista(Matriz_Esparsa *lista) {
    Matriz_Esparsa *aux;

    while (lista != NULL) {
        aux = lista;
        lista = lista->prox;
        free(aux);
    }
}

/* Funcoes de matriz esparsa */

Matriz criar_matriz_vazia(int id, int linhas, int colunas) {
    Matriz matriz;

    matriz.id = id;
    matriz.linhas = linhas;
    matriz.colunas = colunas;
    matriz.inicio = NULL;

    return matriz;
}

Matriz ler_matriz(int id, int linhas, int colunas) {
    Matriz matriz = criar_matriz_vazia(id, linhas, colunas);
    float valor;
    char mensagem[80];

    printf("\nDigite os valores da matriz M%d (%d x %d).\n", id, linhas, colunas);
    printf("Somente valores diferentes de zero serao armazenados na lista encadeada.\n\n");

    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            snprintf(mensagem, sizeof(mensagem), "Valor da posicao [%d][%d]: ", i + 1, j + 1);
            valor = ler_float(mensagem);

            if (valor != 0.0f) {
                matriz.inicio = inserir_nodo(matriz.inicio, valor, i, j);
            }
        }
    }

    return matriz;
}

Matriz somar_matrizes(Matriz primeira, Matriz segunda, int id_resultado) {
    Matriz resultado = criar_matriz_vazia(id_resultado, primeira.linhas, primeira.colunas);
    float soma;

    for (int i = 0; i < primeira.linhas; i++) {
        for (int j = 0; j < primeira.colunas; j++) {
            soma = buscar_dado(primeira.inicio, i, j) + buscar_dado(segunda.inicio, i, j);

            if (soma != 0.0f) {
                resultado.inicio = inserir_nodo(resultado.inicio, soma, i, j);
            }
        }
    }

    return resultado;
}

Matriz subtrair_matrizes(Matriz primeira, Matriz segunda, int id_resultado) {
    Matriz resultado = criar_matriz_vazia(id_resultado, primeira.linhas, primeira.colunas);
    float subtracao;

    for (int i = 0; i < primeira.linhas; i++) {
        for (int j = 0; j < primeira.colunas; j++) {
            subtracao = buscar_dado(primeira.inicio, i, j) - buscar_dado(segunda.inicio, i, j);

            if (subtracao != 0.0f) {
                resultado.inicio = inserir_nodo(resultado.inicio, subtracao, i, j);
            }
        }
    }

    return resultado;
}

Matriz multiplicar_matrizes(Matriz primeira, Matriz segunda, int id_resultado) {
    Matriz resultado = criar_matriz_vazia(id_resultado, primeira.linhas, segunda.colunas);
    float soma;
    float valor_primeira;
    float valor_segunda;

    for (int i = 0; i < primeira.linhas; i++) {
        for (int j = 0; j < segunda.colunas; j++) {
            soma = 0.0f;

            for (int k = 0; k < primeira.colunas; k++) {
                valor_primeira = buscar_dado(primeira.inicio, i, k);
                valor_segunda = buscar_dado(segunda.inicio, k, j);
                soma += valor_primeira * valor_segunda;
            }

            if (soma != 0.0f) {
                resultado.inicio = inserir_nodo(resultado.inicio, soma, i, j);
            }
        }
    }

    return resultado;
}

Matriz transpor_matriz(Matriz matriz, int id_resultado) {
    Matriz resultado = criar_matriz_vazia(id_resultado, matriz.colunas, matriz.linhas);
    Matriz_Esparsa *aux = matriz.inicio;

    while (aux != NULL) {
        resultado.inicio = inserir_nodo(resultado.inicio, aux->dado, aux->col, aux->lin);
        aux = aux->prox;
    }

    return resultado;
}

void imprimir_matriz(Matriz matriz) {
    float valor;

    printf("\nMatriz M%d (%d x %d):\n", matriz.id, matriz.linhas, matriz.colunas);

    for (int i = 0; i < matriz.linhas; i++) {
        for (int j = 0; j < matriz.colunas; j++) {
            valor = buscar_dado(matriz.inicio, i, j);
            printf("%8.2f", valor);
        }

        printf("\n");
    }
}

void imprimir_diagonal_principal(Matriz matriz) {
    int limite;
    float valor;

    if (matriz.linhas < matriz.colunas) {
        limite = matriz.linhas;
    } else {
        limite = matriz.colunas;
    }

    printf("\nDiagonal principal da matriz M%d:\n", matriz.id);

    if (matriz.linhas != matriz.colunas) {
        printf("Observacao: a matriz nao e quadrada. Sera impressa a diagonal ate a menor dimensao.\n");
    }

    for (int i = 0; i < limite; i++) {
        valor = buscar_dado(matriz.inicio, i, i);
        printf("Posicao [%d][%d]: %.2f\n", i + 1, i + 1, valor);
    }
}

void liberar_matriz(Matriz *matriz) {
    if (matriz != NULL) {
        liberar_lista(matriz->inicio);
        matriz->inicio = NULL;
        matriz->linhas = 0;
        matriz->colunas = 0;
        matriz->id = 0;
    }
}

/* Funcoes da lista externa de matrizes */

Nodo_Matriz *alocar_nodo_matriz(Matriz matriz) {
    Nodo_Matriz *novo = malloc(sizeof(Nodo_Matriz));

    if (novo == NULL) {
        printf("Erro de alocacao de memoria para catalogo de matrizes.\n");
        liberar_matriz(&matriz);
        exit(1);
    }

    novo->matriz = matriz;
    novo->prox = NULL;

    return novo;
}

Nodo_Matriz *inserir_matriz(Nodo_Matriz *catalogo, Matriz matriz) {
    Nodo_Matriz *novo = alocar_nodo_matriz(matriz);
    Nodo_Matriz *aux;

    if (catalogo == NULL) {
        return novo;
    }

    aux = catalogo;

    while (aux->prox != NULL) {
        aux = aux->prox;
    }

    aux->prox = novo;

    return catalogo;
}

Matriz *buscar_matriz_por_id(Nodo_Matriz *catalogo, int id) {
    Nodo_Matriz *aux = catalogo;

    while (aux != NULL) {
        if (aux->matriz.id == id) {
            return &aux->matriz;
        }

        aux = aux->prox;
    }

    return NULL;
}

Matriz *selecionar_matriz(Nodo_Matriz *catalogo, const char *mensagem) {
    int id;
    Matriz *matriz;

    listar_matrizes(catalogo);
    id = ler_inteiro(mensagem);
    matriz = buscar_matriz_por_id(catalogo, id);

    if (matriz == NULL) {
        printf("\nMatriz M%d nao encontrada.\n", id);
    }

    return matriz;
}

void listar_matrizes(Nodo_Matriz *catalogo) {
    Nodo_Matriz *aux = catalogo;

    printf("\nMatrizes disponiveis:\n");

    if (aux == NULL) {
        printf("Nenhuma matriz cadastrada.\n");
        return;
    }

    while (aux != NULL) {
        printf("M%d - %d x %d\n", aux->matriz.id, aux->matriz.linhas, aux->matriz.colunas);
        aux = aux->prox;
    }
}

void liberar_catalogo(Nodo_Matriz *catalogo) {
    Nodo_Matriz *aux;

    while (catalogo != NULL) {
        aux = catalogo;
        catalogo = catalogo->prox;
        liberar_matriz(&aux->matriz);
        free(aux);
    }
}
