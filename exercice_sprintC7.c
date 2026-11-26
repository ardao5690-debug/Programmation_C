/* ==========================================================
 * SPRINT C7 : La recherche dans les tableaux
 * Carnet d'adresses avec fonctions de recherche séquentielle
 * ========================================================== */

#include <stdio.h>
#include <string.h>

#define MAX_CONTACTS 10
#define TAILLE_STR 30

// Déclaration des fonctions
void afficherMenu(void);
void afficherContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb);
void ajouterContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int *nb);
int rechercherParNom(char noms[][TAILLE_STR], int nb, char recherche[]);
int rechercherParPrenom(char prenoms[][TAILLE_STR], int nb, char recherche[]);
void modifierContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb);
void supprimerContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int *nb);

int main(void) {
    // Initialisation avec quelques contacts pour tester
    char noms[MAX_CONTACTS][TAILLE_STR] = {"Dupont", "Martin", "Durand"};
    char prenoms[MAX_CONTACTS][TAILLE_STR] = {"Alice", "Lucas", "Emma"};
    char villes[MAX_CONTACTS][TAILLE_STR] = {"Bruxelles", "Paris", "Lyon"};
    int nbContacts = 3;

    int choix;

    printf("===================================\n");
    printf("   SPRINT C7 : RECHERCHE & CARNET  \n");
    printf("===================================\n\n");

    do {
        afficherMenu();
        printf("Votre choix : ");
        scanf("%d", &choix);
        while (getchar() != '\n'); // Vider le tampon

        switch(choix) {
            case 1: // Ajouter
                ajouterContact(noms, prenoms, villes, &nbContacts);
                break;

            case 2: // Afficher
                afficherContacts(noms, prenoms, villes, nbContacts);
                break;

            case 3: { // Rechercher un contact (par nom ou prénom)
                char saisie[TAILLE_STR];
                printf("Entrez le nom ou le prénom à rechercher : ");
                fgets(saisie, TAILLE_STR, stdin);
                saisie[strcspn(saisie, "\n")] = 0;

                int indice = rechercherParNom(noms, nbContacts, saisie);
                if (indice == -1) {
                    indice = rechercherParPrenom(prenoms, nbContacts, saisie);
                }

                if (indice != -1) {
                    printf("\n[TROUVÉ] Contact à l'indice %d :\n", indice);
                    printf("Nom      : %s\n", noms[indice]);
                    printf("Prénom   : %s\n", prenoms[indice]);
                    printf("Ville    : %s\n\n", villes[indice]);
                } else {
                    printf("\n[ABSENT] Aucun contact trouvé pour \"%s\" (Valeur retournée : -1).\n\n", saisie);
                }
                break;
            }

            case 4: // Modifier
                modifierContact(noms, prenoms, villes, nbContacts);
                break;

            case 5: // Supprimer
                supprimerContact(noms, prenoms, villes, &nbContacts);
                break;

            case 0: // Quitter
                printf("Fermeture du programme. À bientôt !\n");
                break;

            default:
                printf("Choix invalide. Réessayez.\n\n");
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
    printf("1. Ajouter\n");
    printf("2. Afficher\n");
    printf("3. Rechercher un contact\n");
    printf("4. Modifier un contact\n");
    printf("5. Supprimer un contact\n");
    printf("0. Quitter\n");
    printf("-----------------------------------\n");
}

void afficherContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb) {
    printf("\n--- Liste des contacts (%d/%d) ---\n", nb, MAX_CONTACTS);
    if (nb == 0) {
        printf("Aucun contact en mémoire.\n\n");
        return;
    }
    for (int i = 0; i < nb; i++) {
        printf("[%d] %s %s - Ville : %s\n", i, prenoms[i], noms[i], villes[i]);
    }
    printf("\n");
}

void ajouterContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int *nb) {
    if (*nb < MAX_CONTACTS) {
        printf("Nom : ");
        fgets(noms[*nb], TAILLE_STR, stdin);
        noms[*nb][strcspn(noms[*nb], "\n")] = 0;

        printf("Prénom : ");
        fgets(prenoms[*nb], TAILLE_STR, stdin);
        prenoms[*nb][strcspn(prenoms[*nb], "\n")] = 0;

        printf("Ville : ");
        fgets(villes[*nb], TAILLE_STR, stdin);
        villes[*nb][strcspn(villes[*nb], "\n")] = 0;

        (*nb)++;
        printf("Contact ajouté avec succès !\n\n");
    } else {
        printf("Erreur : Le carnet est plein !\n\n");
    }
}

// Fonction de recherche séquentielle par nom (retourne l'indice ou -1)
int rechercherParNom(char noms[][TAILLE_STR], int nb, char recherche[]) {
    for (int i = 0; i < nb; i++) {
        if (strcmp(noms[i], recherche) == 0) {
            return i; // Arrêt dès qu'on trouve
        }
    }
    return -1; // Non trouvé
}

// Fonction de recherche séquentielle par prénom (retourne l'indice ou -1)
int rechercherParPrenom(char prenoms[][TAILLE_STR], int nb, char recherche[]) {
    for (int i = 0; i < nb; i++) {
        if (strcmp(prenoms[i], recherche) == 0) {
            return i; // Arrêt dès qu'on trouve
        }
    }
    return -1; // Non trouvé
}

void modifierContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb) {
    int indice;
    afficherContacts(noms, prenoms, villes, nb);
    if (nb == 0) return;

    printf("Entrez l'indice du contact à modifier : ");
    scanf("%d", &indice);
    while (getchar() != '\n');

    if (indice >= 0 && indice < nb) {
        printf("Nouveau nom : ");
        fgets(noms[indice], TAILLE_STR, stdin);
        noms[indice][strcspn(noms[indice], "\n")] = 0;

        printf("Nouveau prénom : ");
        fgets(prenoms[indice], TAILLE_STR, stdin);
        prenoms[indice][strcspn(prenoms[indice], "\n")] = 0;

        printf("Nouvelle ville : ");
        fgets(villes[indice], TAILLE_STR, stdin);
        villes[indice][strcspn(villes[indice], "\n")] = 0;

        printf("Modifications enregistrées !\n\n");
    } else {
        printf("Indice invalide.\n\n");
    }
}

void supprimerContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int *nb) {
    int indice;
    afficherContacts(noms, prenoms, villes, *nb);
    if (*nb == 0) return;

    printf("Entrez l'indice du contact à supprimer : ");
    scanf("%d", &indice);
    while (getchar() != '\n');

    if (indice >= 0 && indice < *nb) {
        for (int i = indice; i < *nb - 1; i++) {
            strcpy(noms[i], noms[i + 1]);
            strcpy(prenoms[i], prenoms[i + 1]);
            strcpy(villes[i], villes[i + 1]);
        }
        (*nb)--;
        printf("Contact supprimé avec succès !\n\n");
    } else {
        printf("Indice invalide.\n\n");
    }
}