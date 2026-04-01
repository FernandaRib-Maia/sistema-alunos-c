#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define max 100

typedef struct {
    char nome[max];
    char cpf[12]; // 11 dígitos + caractere nulo
    float nota;
} Aluno;

Aluno aluno[max];

int qtdAlunos = 0;

//Protótipos
void cadastrarAluno();
int validarCpf(char cpf[]);
void listarAluno();
void buscarAluno();

void cadastrarAluno()
{
    if (qtdAlunos >= max){
        printf("\nNão é possível cadastrar mais alunos.\n");
        return;
    }
    Aluno novo;

    printf("\n----- Cadastro de Aluno -----\n");
    printf("\nNome: ");
    fgets(novo.nome, max, stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0';

    int valido;
    do{
        printf("CPF: ");
        fgets(novo.cpf, 12, stdin);
        novo.cpf[strcspn(novo.cpf, "\n")] = '\0';

        valido = validarCpf(novo.cpf);

        if(!valido){
        printf("\nCPF inválido! Digite exatamente 11 números.\n");
        }
    } while (!valido);

    printf("Nota: ");
    scanf("%f", &novo.nota);
    while(getchar() != '\n');

    aluno[qtdAlunos++] = novo;
    printf("\nAluno cadastrado com sucesso!\n");
}
int validarCpf(char cpf[])
{
    if(strlen(cpf) != 11){
        return 0;
    }
    for (int i = 0; i < 11; i++){
        if (cpf[i] < '0' || cpf[i] > '9'){
            return 0;
        }
    }
    return 1;
}
void listarAluno()
{
    if(qtdAlunos == 0){
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    printf("\n\tLista de Alunos\n");
    for (int i = 0; i < qtdAlunos; i++){
        printf("Aluno %d: \n", i + 1);
        printf("Nome: %s\n", aluno[i].nome);
        printf("CPF: %s\n", aluno[i].cpf);
        printf("Nota: %.2f\n", aluno[i].nota);
    }
}

void buscarAluno()
{
    if(qtdAlunos == 0){
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    char busca[max];
    printf("\nDigite o nome que deseja pesquisar:\n");
    fgets(busca, max, stdin);
    busca[strcspn(busca, "\n")] = '\0';
    int encontrado = 0;
    for (int i = 0; i < qtdAlunos; i++){
        if(strstr(aluno[i].nome, busca) != NULL){
            encontrado = 1;
            printf("\n--------------------------\n");
            printf("Aluno %d: \n", i + 1);
            printf("Nome: %s \n", aluno[i].nome);
            printf("CPF: %s\n", aluno[i].cpf);
            printf("Nota: %.2f\n", aluno[i].nota);
        }
    }
    if (!encontrado){
        printf("\nNenhum aluno encontrado com esse nome.\n");
    }
}

int main(void)
{
    int opcao = -1;
    setlocale(LC_ALL, "portuguese");

    while(opcao != 0){
        printf("\n--------------------------");
        printf("\n\tMenu de Opções\n");
        printf("\n1 - Cadastrar aluno\n");
        printf("2 - Listar aluno\n");
        printf("3 - Buscar aluno\n");
        printf("0 - Sair\n");
        printf("--------------------------\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        while(getchar() != '\n');


        switch(opcao){
        case 0:
            printf("\nSaindo...\n");
            break;
        case 1:
            cadastrarAluno();
            break;
        case 2:
            listarAluno();
            break;
        case 3:
            buscarAluno();
            break;
        default:
            printf("\nOpção Inválida!\n");
            break;
        }
    }
    return 0;
}
