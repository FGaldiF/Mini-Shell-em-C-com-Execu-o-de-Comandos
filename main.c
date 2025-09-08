#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    char comando[50];

    while (1) {
        printf("Digite um comando (copy, dir, type, exit): ");
        scanf("%s", comando);

        if (strcmp(comando, "exit") == 0) {
            printf("Saindo do programa...\n");
            break;
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("Erro no fork");
            exit(1);
        }
        else if (pid == 0) { 
            if (strcmp(comando, "copy") == 0) {
                execl("/bin/cp", "cp", "arquivo1.txt", "arquivo2.txt", (char *)NULL);
            } 
            else if (strcmp(comando, "dir") == 0) {
                execl("/bin/ls", "ls", "-l", (char *)NULL);
            } 
            else if (strcmp(comando, "type") == 0) {
                execl("/bin/cat", "cat", "arquivo1.txt", (char *)NULL);
            } 
            else {
                printf("Comando inválido!\n");
                exit(1);
            }
            perror("Erro no exec"); 
            exit(1);
        } 
        else { 
            wait(NULL);
        }
    }

    return 0;
}