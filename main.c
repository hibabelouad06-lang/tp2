#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

typedef struct Client {
    char nom_complet[50];
    char ville[30];
    float consommation_kwh;
    char date_enregistrement[25];
} Client;

/* Vide ce qui reste dans le buffer d'entree apres un scanf */
void vider_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void) {
    int n, i;
    Client *clients;
    time_t maintenant;

    
    printf("Nombre de clients a enregistrer : ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Nombre invalide.\n");
        return 1;
    }
    vider_buffer();


    clients = (Client *)malloc(n * sizeof(Client));
    if (clients == NULL) {
        printf("Erreur : allocation memoire impossible.\n");
        return 1;
    }


    for (i = 0; i < n; i++) {
        printf("\n--- Client %d ---\n", i + 1);

        printf("Nom complet : ");
        fgets(clients[i].nom_complet, sizeof(clients[i].nom_complet), stdin);
        clients[i].nom_complet[strcspn(clients[i].nom_complet, "\n")] = '\0';
        /* ctype.h : premiere lettre en majuscule */
        clients[i].nom_complet[0] = toupper((unsigned char)clients[i].nom_complet[0]);

        printf("Ville : ");
        fgets(clients[i].ville, sizeof(clients[i].ville), stdin);
        clients[i].ville[strcspn(clients[i].ville, "\n")] = '\0';

        printf("Consommation (kWh) : ");
        scanf("%f", &clients[i].consommation_kwh);
        vider_buffer();

    
        maintenant = time(NULL);
        strftime(clients[i].date_enregistrement,
                sizeof(clients[i].date_enregistrement),
            "%d/%m/%Y %H:%M:%S", localtime(&maintenant));
    }


    printf("%-4s %-22s %-14s %-12s %-20s\n",
            "N", "Nom", "Ville", "kWh", "Date");
    printf("-------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-4d %-22s %-14s %-12.2f %-20s\n",
                i + 1,
                clients[i].nom_complet,
                clients[i].ville,
                clients[i].consommation_kwh,
                clients[i].date_enregistrement);
    }


    free(clients);
    clients = NULL;

    return 0;
}
