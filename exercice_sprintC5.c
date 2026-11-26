
#include <stdio.h>
#include <string.h>

#define MAX_CONTACTS 10
#define TAILLE_STR 30

// Déclaration des fonctions pour structurer le code
void afficherMenu(void);
void afficherContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb);
void rechercherPrenom(char prenoms[][TAILLE_STR], int nb);
void modifierContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb);

int main(void) {
    // Tableaux 2D pour stocker les contacts (10 contacts max)
    char noms[MAX_CONTACTS][TAILLE_STR] = {"Dupont", "Martin", "Durand"};
    char prenoms[MAX_CONTACTS][TAILLE_STR] = {"Alice", "Lucas", "Emma"};
    char villes[MAX_CONTACTS][TAILLE_STR] = {"Bruxelles", "Paris", "Lyon"};
    int nbContacts = 3; // Nombre actuel de contacts enregistrés

    int choix;

    printf("===================================\n");
    printf("   SPRINT C5 : MINI CARNET D'ADRESSES\n");
    printf("===================================\n\n");

    do {
        afficherMenu();
        printf("Votre choix : ");
        scanf("%d", &choix);
        
        // Vider le tampon d'entrée pour éviter les bugs avec fgets/scanf
        while (getchar() != '\n');

        switch(choix) {
            case 1: // Ajouter un contact
                if (nbContacts < MAX_CONTACTS) {
                    printf("Entrez le nom : ");
                    fgets(noms[nbContacts], TAILLE_STR, stdin);
                    noms[nbContacts][strcspn(noms[nbContacts], "\n")] = 0; // Supprimer le \n

                    printf("Entrez le prénom : ");
                    fgets(prenoms[nbContacts], TAILLE_STR, stdin);
                    prenoms[nbContacts][strcspn(prenoms[nbContacts], "\n")] = 0;

                    printf("Entrez la ville : ");
                    fgets(villes[nbContacts], TAILLE_STR, stdin);
                    villes[nbContacts][strcspn(villes[nbContacts], "\n")] = 0;

                    nbContacts++;
                    printf("Contact ajouté avec succès !\n\n");
                } else {
                    printf("Erreur : Le carnet est complet !\n\n");
                }
                break;

            case 2: // Afficher les contacts
                afficherContacts(noms, prenoms, villes, nbContacts);
                break;

            case 3: // Rechercher un prénom
                rechercherPrenom(prenoms, nbContacts);
                break;

            case 4: // Modifier un contact
                modifierContact(noms, prenoms, villes, nbContacts);
                break;

            case 0: // Quitter
                printf("Fermeture du carnet d'adresses. Au revoir !\n");
                break;

            default:
                printf("Choix invalide. Veuillez réessayer.\n\n");
        }
    } while (choix != 0);

    return 0;
}

// ==========================================
// Définition des fonctions
// ==========================================

void afficherMenu(void) {
    printf("-----------------------------------\n");
    printf("          CARNET D'ADRESSES        \n");
    printf("-----------------------------------\n");
    printf("1. Ajouter un contact\n");
    printf("2. Afficher les contacts\n");
    printf("3. Rechercher un prénom\n");
    printf("4. Modifier un contact\n");
    printf("0. Quitter\n");
    printf("-----------------------------------\n");
}

void afficherContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb) {
    printf("\n--- Liste des contacts (%d/%d) ---\n", nb, MAX_CONTACTS);
    if (nb == 0) {
        printf("Aucun contact enregistré.\n\n");
        return;
    }
    for (int i = 0; i < nb; i++) {
        printf("[%d] %s %s - Ville : %s\n", i, prenoms[i], noms[i], villes[i]);
    }
    printf("\n");
}

void rechercherPrenom(char prenoms[][TAILLE_STR], int nb) {
    char recherche[TAILLE_STR];
    int trouve = 0;

    printf("Entrez le prénom à rechercher : ");
    fgets(recherche, TAILLE_STR, stdin);
    recherche[strcspn(recherche, "\n")] = 0;

    for (int i = 0; i < nb; i++) {
        if (strcmp(prenoms[i], recherche) == 0) {
            printf("Trouvé ! Le prénom \"%s\" est présent à l'indice %d.\n\n", recherche, i);
            trouve = 1;
            break;
        }
    }
    if (!trouve) {
        printf("Le prénom \"%s\" n'a pas été trouvé dans le carnet.\n\n", recherche);
    }
}

void modifierContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb) {
    int indice;
    afficherContacts(noms, prenoms, villes, nb);
    if (nb == 0) return;

    printf("Entrez l'indice du contact à modifier (0 à %d) : ", nb - 1);
    scanf("%d", &indice);
    while (getchar() != '\n');

    if (indice >= 0 && indice < nb) {
        printf("Nouveau nom pour %s : ", noms[indice]);
        fgets(noms[indice], TAILLE_STR, stdin);
        noms[indice][strcspn(noms[indice], "\n")] = 0;

        printf("Nouveau prénom : ");
        fgets(prenoms[indice], TAILLE_STR, stdin);
        prenoms[indice][strcspn(prenoms[indice], "\n")] = 0;

        printf("Nouvelle ville : ");
        fgets(villes[indice], TAILLE_STR, stdin);
        villes[indice][strcspn(villes[indice], "\n")] = 0;

        printf("Contact modifié avec succès !\n\n");
    } else {
        printf("Indice invalide.\n\n");
    }
}