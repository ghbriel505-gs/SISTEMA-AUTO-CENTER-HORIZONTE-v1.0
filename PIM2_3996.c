/*
 * Sistema de cadastro de clientes e veículos (terminal)
 * Usa apenas: funções, condicionais, repetição, vetores e matrizes.
 *
 * Compilar: gcc oficina.c -o oficina
 * Executar: ./oficina
 */

#include <stdio.h>

/* definições de constantes*/
#define MAX_CLI 500
#define MAX_VEI 1000
#define TAM 500
#define SENHA_ADMIN "admin123"

/* variaveis globais */
/* clientes[i][0]=nome  [1]=cpf  [2]=telefone */
char clientes[MAX_CLI][3][TAM];
int cliente_ativo[MAX_CLI];

/* veiculos[i][0]=placa [1]=marca [2]=modelo [3]=ano [4]=motor [5]=combustivel [6]=cpf do dono  */
char veiculos[MAX_VEI][7][TAM];
int veiculo_ativo[MAX_VEI];

/* rotulos para exibi~ção */
const char *rotulos_cli[3] = {"Nome", "CPF", "Telefone"};
const char *rotulos_vei[7] = {"Placa", "Marca", "Modelo", "Ano", "Motor", "Combustível", "CPF do dono"};

/* ---------- utilitários de texto ---------- */
/* compara as strings e retorna 1 se forem iguais, 0 caso contrário */
int igual(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == b[i];
}

/* copia uma string para outra */
void copiar(char dest[], const char orig[]) {
    int i = 0;
    while (orig[i] != '\0') {
        dest[i] = orig[i];
        i++;
    }
    dest[i] = '\0';
}

/* verifica se uma string está vazia */
int vazio(const char s[]) {
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] != ' ' && s[i] != '\t') return 0;
        i++;
    }
    return 1;
}

/* converte uma string para maiusculas */
void maiuscula(char s[]) {
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = s[i] - 32;
        i++;
    }
}

/* Lê uma linha inteira (sem estourar o buffer) */
void ler_texto(const char msg[], char dest[]) {
    int c, i = 0;
    printf("%s", msg);
    while ((c = getchar()) != '\n' && c != EOF) {
        if (i < TAM - 1) {
            dest[i] = (char)c;
            i++;
        }
    }
    dest[i] = '\0';
}

/* Repete a pergunta até o campo ser preenchido */
void ler_obrigatorio(const char rotulo[], char dest[]) {
    char msg[TAM + 10];
    int i = 0, j = 0;
    while (rotulo[i] != '\0') { msg[j++] = rotulo[i++]; }
    msg[j++] = ':'; msg[j++] = ' '; msg[j] = '\0';

    do {
        ler_texto(msg, dest);
        if (vazio(dest)) {
            printf("  >> Campo obrigatorio! Preencha %s.\n", rotulo);
        }
    } while (vazio(dest));
}

/* Lê uma opção do menu */
int ler_opcao(void) {
    char buf[TAM];
    ler_texto("Opcao: ", buf);
    if (buf[0] >= '0' && buf[0] <= '9' && buf[1] == '\0') return buf[0] - '0';
    return -1;
}

/* ---------- buscas ---------- */

int buscar_cliente(const char cpf[]) {
    int i;
    for (i = 0; i < MAX_CLI; i++) {
        if (cliente_ativo[i] && igual(clientes[i][1], cpf)) return i;
    }
    return -1;
}

int buscar_veiculo(const char placa[]) {
    int i;
    for (i = 0; i < MAX_VEI; i++) {
        if (veiculo_ativo[i] && igual(veiculos[i][0], placa)) return i;
    }
    return -1;
}

/* Retorna a posição de uma célula livre no vetor de clientes */
int posicao_livre_cliente(void) {
    int i;
    for (i = 0; i < MAX_CLI; i++) if (!cliente_ativo[i]) return i;
    return -1;
}

int posicao_livre_veiculo(void) {
    int i;
    for (i = 0; i < MAX_VEI; i++) if (!veiculo_ativo[i]) return i;
    return -1;
}

/* Verifica se um cliente possui veículos registrados */
int cliente_tem_veiculos(const char cpf[]) {
    int i;
    for (i = 0; i < MAX_VEI; i++) {
        if (veiculo_ativo[i] && igual(veiculos[i][6], cpf)) return 1;
    }
    return 0;
}

/* Autorização para exclusão */
int autorizado(void) {
    char senha[TAM];
    ler_texto("Senha de administrador: ", senha);
    if (igual(senha, SENHA_ADMIN)) return 1;
    printf("  >> Senha incorreta. Operacao nao autorizada.\n");
    return 0;
}

/* ---------- exibição ---------- */

void mostrar_cliente(int i) {
    int k;
    for (k = 0; k < 3; k++) printf("  %-12s: %s\n", rotulos_cli[k], clientes[i][k]);
}

void mostrar_veiculo(int i) {
    int k;
    for (k = 0; k < 7; k++) printf("  %-12s: %s\n", rotulos_vei[k], veiculos[i][k]);
}

/* ---------- cadastrar ---------- */

void cadastrar_cliente(void) {
    char cpf[TAM];
    int pos;

    printf("\n=== CADASTRAR CLIENTE ===\n");
    ler_obrigatorio("CPF", cpf);

    pos = buscar_cliente(cpf);
    if (pos != -1) {
        printf("  >> Cliente ja cadastrado:\n");
        mostrar_cliente(pos);
        return;
    }

    pos = posicao_livre_cliente();
    if (pos == -1) {
        printf("  >> Limite de clientes atingido.\n");
        return;
    }

    printf("  Cliente nao encontrado. Novo cadastro:\n");
    copiar(clientes[pos][1], cpf);
    ler_obrigatorio("Nome", clientes[pos][0]);
    ler_obrigatorio("Telefone", clientes[pos][2]);
    cliente_ativo[pos] = 1;
    printf("  >> Cliente cadastrado com sucesso!\n");
}

void registrar_veiculo(void) {
    char cpf[TAM], placa[TAM];
    int dono, pos;

    printf("\n=== REGISTRAR VEICULO ===\n");
    ler_obrigatorio("CPF do dono", cpf);

    dono = buscar_cliente(cpf);
    if (dono == -1) {
        printf("  >> Cliente nao cadastrado. Cadastre o cliente primeiro.\n");
        return;
    }
    printf("  Dono: %s\n", clientes[dono][0]);

    ler_obrigatorio("Placa", placa);
    maiuscula(placa);

    pos = buscar_veiculo(placa);
    if (pos != -1) {
        printf("  >> Veiculo ja registrado:\n");
        mostrar_veiculo(pos);
        return;
    }

    pos = posicao_livre_veiculo();
    if (pos == -1) {
        printf("  >> Limite de veiculos atingido.\n");
        return;
    }

    copiar(veiculos[pos][0], placa);
    ler_obrigatorio("Marca", veiculos[pos][1]);
    ler_obrigatorio("Modelo", veiculos[pos][2]);
    ler_obrigatorio("Ano", veiculos[pos][3]);
    ler_obrigatorio("Motor", veiculos[pos][4]);
    ler_obrigatorio("Combustivel", veiculos[pos][5]);
    copiar(veiculos[pos][6], cpf);
    veiculo_ativo[pos] = 1;
    printf("  >> Veiculo registrado com sucesso!\n");
}

/* ---------- consultar ---------- */

void consultar_cliente(void) {
    char cpf[TAM];
    int pos, i, achou = 0;

    ler_obrigatorio("CPF", cpf);
    pos = buscar_cliente(cpf);
    if (pos == -1) {
        printf("  >> Cliente nao encontrado.\n");
        return;
    }
    printf("\n--- Cliente ---\n");
    mostrar_cliente(pos);
    printf("--- Veiculos do cliente ---\n");
    for (i = 0; i < MAX_VEI; i++) {
        if (veiculo_ativo[i] && igual(veiculos[i][6], cpf)) {
            mostrar_veiculo(i);
            printf("  ----\n");
            achou = 1;
        }
    }
    if (!achou) printf("  (nenhum veiculo registrado)\n");
}

/* Consulta informações de um veículo pelo número da placa */
void consultar_veiculo(void) {
    char placa[TAM];
    int pos, dono;

    ler_obrigatorio("Placa", placa);
    maiuscula(placa);
    pos = buscar_veiculo(placa);
    if (pos == -1) {
        printf("  >> Veiculo nao encontrado.\n");
        return;
    }
    printf("\n--- Veiculo ---\n");
    mostrar_veiculo(pos);
    dono = buscar_cliente(veiculos[pos][6]);
    if (dono != -1) printf("  Nome do dono: %s\n", clientes[dono][0]);
}

/* Lista todos os clientes e veículos */
void listar_todos(void) {
    int i, total = 0;

    printf("\n--- Todos os clientes ---\n");
    for (i = 0; i < MAX_CLI; i++) {
        if (cliente_ativo[i]) {
            mostrar_cliente(i);
            printf("  ----\n");
            total++;
        }
    }
    if (total == 0) printf("  (nenhum cliente)\n");

    total = 0;
    printf("\n--- Todos os veiculos ---\n");
    for (i = 0; i < MAX_VEI; i++) {
        if (veiculo_ativo[i]) {
            mostrar_veiculo(i);
            printf("  ----\n");
            total++;
        }
    }
    if (total == 0) printf("  (nenhum veiculo)\n");
}

/* Exibe o menu de consultas */
void menu_consultar(void) {
    int op;
    do {
        printf("\n=== CONSULTAR ===\n");
        printf("1 - Cliente (por CPF)\n2 - Veiculo (por placa)\n3 - Listar tudo\n0 - Voltar\n");
        op = ler_opcao();
        if (op == 1) consultar_cliente();
        else if (op == 2) consultar_veiculo();
        else if (op == 3) listar_todos();
        else if (op != 0) printf("  >> Opcao invalida.\n");
    } while (op != 0);
}

/* ---------- atualizar ---------- */

void atualizar_cliente(void) {
    char cpf[TAM];
    int pos, op;

    ler_obrigatorio("CPF do cliente", cpf);
    pos = buscar_cliente(cpf);
    if (pos == -1) {
        printf("  >> Cliente nao encontrado.\n");
        return;
    }
    do {
        printf("\n--- Atualizar cliente ---\n");
        mostrar_cliente(pos);
        printf("1 - Nome\n2 - Telefone\n0 - Voltar\n");
        op = ler_opcao();
        if (op == 1) ler_obrigatorio("Novo nome", clientes[pos][0]);
        else if (op == 2) ler_obrigatorio("Novo telefone", clientes[pos][2]);
        else if (op != 0) printf("  >> Opcao invalida.\n");
        if (op == 1 || op == 2) printf("  >> Dado atualizado!\n");
    } while (op != 0);
}

void atualizar_veiculo(void) {
    char placa[TAM];
    int pos, op;

    ler_obrigatorio("Placa do veiculo", placa);
    maiuscula(placa);
    pos = buscar_veiculo(placa);
    if (pos == -1) {
        printf("  >> Veiculo nao encontrado.\n");
        return;
    }
    do {
        printf("\n--- Atualizar veiculo ---\n");
        mostrar_veiculo(pos);
        printf("1 - Marca\n2 - Modelo\n3 - Ano\n4 - Motor\n5 - Combustivel\n0 - Voltar\n");
        op = ler_opcao();
        if (op == 1) ler_obrigatorio("Nova marca", veiculos[pos][1]);
        else if (op == 2) ler_obrigatorio("Novo modelo", veiculos[pos][2]);
        else if (op == 3) ler_obrigatorio("Novo ano", veiculos[pos][3]);
        else if (op == 4) ler_obrigatorio("Novo motor", veiculos[pos][4]);
        else if (op == 5) ler_obrigatorio("Novo combustivel", veiculos[pos][5]);
        else if (op != 0) printf("  >> Opcao invalida.\n");
        if (op >= 1 && op <= 5) printf("  >> Dado atualizado!\n");
    } while (op != 0);
}

void menu_atualizar(void) {
    int op;
    do {
        printf("\n=== ATUALIZAR ===\n");
        printf("1 - Cliente\n2 - Veiculo\n0 - Voltar\n");
        op = ler_opcao();
        if (op == 1) atualizar_cliente();
        else if (op == 2) atualizar_veiculo();
        else if (op != 0) printf("  >> Opcao invalida.\n");
    } while (op != 0);
}

/* ---------- excluir (exige autorização) ---------- */

void excluir_cliente(void) {
    char cpf[TAM];
    int pos;

    ler_obrigatorio("CPF do cliente", cpf);
    pos = buscar_cliente(cpf);
    if (pos == -1) {
        printf("  >> Cliente nao encontrado.\n");
        return;
    }
    if (cliente_tem_veiculos(cpf)) {
        printf("  >> Nao e possivel excluir: o cliente possui veiculos registrados.\n");
        printf("     Exclua os veiculos primeiro.\n");
        return;
    }
    if (!autorizado()) return;
    cliente_ativo[pos] = 0;
    printf("  >> Cliente excluido.\n");
}

void excluir_veiculo(void) {
    char placa[TAM];
    int pos;

    ler_obrigatorio("Placa do veiculo", placa);
    maiuscula(placa);
    pos = buscar_veiculo(placa);
    if (pos == -1) {
        printf("  >> Veiculo nao encontrado.\n");
        return;
    }
    if (!autorizado()) return;
    veiculo_ativo[pos] = 0;
    printf("  >> Veiculo excluido.\n");
}

void menu_excluir(void) {
    int op;
    do {
        printf("\n=== EXCLUIR (requer autorizacao) ===\n");
        printf("1 - Cliente\n2 - Veiculo\n0 - Voltar\n");
        op = ler_opcao();
        if (op == 1) excluir_cliente();
        else if (op == 2) excluir_veiculo();
        else if (op != 0) printf("  >> Opcao invalida.\n");
    } while (op != 0);
}

/* ---------- programa principal ---------- */

int main(void) {
    int op, i;

    for (i = 0; i < MAX_CLI; i++) cliente_ativo[i] = 0;
    for (i = 0; i < MAX_VEI; i++) veiculo_ativo[i] = 0;

    do {
        printf("\n===== SISTEMA DE CLIENTES E VEICULOS =====\n");
        printf("1 - Cadastrar cliente\n");
        printf("2 - Registrar veiculo\n");
        printf("3 - Consultar informacoes\n");
        printf("4 - Atualizar dados\n");
        printf("5 - Excluir registros\n");
        printf("0 - Sair\n");
        op = ler_opcao();

        if (op == 1) cadastrar_cliente();
        else if (op == 2) registrar_veiculo();
        else if (op == 3) menu_consultar();
        else if (op == 4) menu_atualizar();
        else if (op == 5) menu_excluir();
        else if (op != 0) printf("  >> Opcao invalida.\n");
    } while (op != 0);

    printf("Encerrando o sistema...\n");
    return 0;
}