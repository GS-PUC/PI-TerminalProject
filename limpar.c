#include <stdio.h>
#include <stdlib.h>

// Limpa a tela do terminal (equivalente ao "clear" do Linux ou ao "cls" do Windows).
void limpar(void) {

    // Apaga o que ainda estiver no buffer antes de limpar a tela.
    fflush(stdout);

    // No Windows o comando do sistema e "cls"; nos demais sistemas e "clear".
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif

}
