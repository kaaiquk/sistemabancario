#include <stdio.h>
#include <string.h>
#include <sqlite3.h>

int main (){
    int novousuario=0, tentativas=5, opc=0;
    char containdef[20], senhaindef[20], conta[20], senha[20];

    sqlite3 *db;

    // Abre ou cria o banco de dados
    if (sqlite3_open("buckme.db", &db) != SQLITE_OK) {
        printf("Erro ao abrir banco de dados!\n");
        return 1;
    }

    // Aqui você coloca a criação das tabelas SQL

    // Aqui começa seu sistema de cadastro e login

    // Depois vem o menu bancário

    printf("=======BUCK ME=======\n");

    // Loop para registro e login do usuário
    while (strcmp(conta, containdef) != 0 || strcmp(senha, senhaindef) != 0){
        if (novousuario==0){
            printf("Registro de novo usuario\n");
            printf("\nDigite um email para a conta: ");
            scanf("%19s", containdef);
            printf("\nDigite uma senha para a conta: ");
            scanf("%19s", senhaindef);
            novousuario=1;
        } else {
            printf("\nDigite o email da conta: ");
            scanf("%19s", conta);
            printf("\nDigite a senha da conta: ");
            scanf("%19s", senha);
            // Verifica se o login foi bem-sucedido
            if (strcmp(conta, containdef) == 0 && strcmp(senha, senhaindef) == 0){
                printf("\nLogin bem sucedido!\n");
                break;
            } else {
                printf("\nEmail ou senha incorretos. Tente novamente.\n");
                printf("Tentativas restantes: %d\n", tentativas-1);
                tentativas--;
                if (tentativas == 0){
                    printf("\nNumero maximo de tentativas atingido. Conta bloqueada!.\n");
                    return 0;
                }
            }
        }
    }

    printf("\n=========================\n");
    printf("Obrigado por usar o Buck Me!\n");
    printf("Desenvolvido por: Kaique Santos\n");
    printf("=========================\n");

    float saldo = 0.0;
    // Loop para operações bancárias
    while (opc != 3){
        printf("\nSaldo: %.2f\n", saldo);
        printf("1 - Depositar\n");
        printf("2 - Sacar\n");
        printf("3 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opc);

        // Estrutura switch para o menu de operações
        switch (opc){
            case 1:
                float deposito;
                printf("Digite o valor a ser depositado: ");
                scanf("%f", &deposito);
                saldo += deposito;
                printf("O deposito de R$ %.2f foi realizado com sucesso!\n", deposito);
                break;
            case 2:
                float saque;
                printf("Digite o valor a ser sacado: ");
                scanf("%f", &saque);
                if (saque <= saldo){
                    saldo -= saque;
                    printf("O saque de R$ %.2f foi realizado com sucesso!\n", saque);
                } else {
                    printf("Saldo insuficiente para o saque.\n");
                }
                break;
            case 3:
                printf("Encerrando sessão... Volte sempre!\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    }

    sqlite3_close(db);
    return 0;

}