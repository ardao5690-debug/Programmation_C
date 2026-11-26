/* ==========================================================
 * SPRINT C8 : Trier des données en C
 * Carnet d'adresses avec option de tri alphabétique
 * ========================================================== */

#include <stdio.h>
#include <string.h>

#define MAX_CONTACTS 10
#define TAILLE_STR 30
#define NOM_FICHIER "contacts.txt"

// Déclaration des fonctions
void afficherMenu(void);
void afficherContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb);
void ajouterContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int *nb);
void rechercherContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb);
void modifierContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb);
void supprimerContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int *nb);
void trierContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb);
void sauvegarderContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb);
void chargerContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int *nb);

int main(void) {
    char noms[MAX_CONTACTS][TAILLE_STR];
    char prenoms[MAX_CONTACTS][TAILLE_STR];
    char villes[MAX_CONTACTS][TAILLE_STR];
    int nbContacts = 0;

    // Chargement automatique au démarrage
    chargerContacts(noms, prenoms, villes, &nbContacts);

    int choix;

    printf("===================================\n");
    printf("   SPRINT C8 : TRI DES CONTACTS    \n");
    printf("===================================\n\n");

    do {
        afficherMenu();
        printf("Votre choix : ");
        scanf("%d", &choix);
        while (getchar() != '\n'); // Vider le tampon

        switch(choix) {
            case 1:
                ajouterContact(noms, prenoms, villes, &nbContacts);
                break;
            case 2:
                afficherContacts(noms, prenoms, villes, nbContacts);
                break;
            case 3:
                rechercherContact(noms, prenoms, villes, nbContacts);
                break;
            case 4:
                modifierContact(noms, prenoms, villes, nbContacts);
                break;
            case 5:
                supprimerContact(noms, prenoms, villes, &nbContacts);
                break;
            case 6: // Option de tri (Sprint C8)
                trierContacts(noms, prenoms, villes, nbContacts);
                break;
            case 0:
                sauvegarderContacts(noms, prenoms, villes, nbContacts);
                printf("Sauvegarde effectuée. Fermeture du programme. À bientôt !\n");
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
    printf("1. Ajouter un contact\n");
    printf("2. Afficher les contacts\n");
    printf("3. Rechercher un contact\n");
    printf("4. Modifier un contact\n");
    printf("5. Supprimer un contact\n");
    printf("6. Trier les contacts (par nom)\n");
    printf("0. Quitter (et sauvegarder)\n");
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

void rechercherContact(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb) {
    char saisie[TAILLE_STR];
    int trouve = 0;

    printf("Entrez le nom ou le prénom à rechercher : ");
    fgets(saisie, TAILLE_STR, stdin);
    saisie[strcspn(saisie, "\n")] = 0;

    for (int i = 0; i < nb; i++) {
        if (strcmp(noms[i], saisie) == 0 || strcmp(prenoms[i], saisie) == 0) {
            printf("\n[TROUVÉ] Indice %d :\n", i);
            printf("Nom      : %s\n", noms[i]);
            printf("Prénom   : %s\n", prenoms[i]);
            printf("Ville    : %s\n\n", villes[i]);
            trouve = 1;
        }
    }
    if (!trouve) {
        printf("\n[ABSENT] Aucun contact trouvé pour \"%s\" (Valeur retournée : -1).\n\n", saisie);
    }
}

// Fonction de tri à bulles alphabétique par nom
void trierContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb) {
    if (nb < 2) {
        printf("Pas assez de contacts pour effectuer un tri.\n\n");
        return;
    }

    char temp[TAILLE_STR];

    for (int i = 0; i < nb - 1; i++) {
        for (int j = 0; j < nb - i - 1; j++) {
            // Si le nom actuel est "plus grand" alphabétiquement que le suivant, on les échange
            if (strcmp(noms[j], noms[j + 1]) > 0) {
                // Échange des noms
                strcpy(temp, noms[j]);
                strcpy(noms[j], noms[j + 1]);
                strcpy(noms[j + 1], temp);

                // Échange des prénoms associés pour garder la cohérence
                strcpy(temp, prenoms[j]);
                strcpy(prenoms[j], prenoms[j + 1]);
                strcpy(prenoms[j + 1], temp);

                // Échange des villes associées
                strcpy(temp, villes[j]);
                strcpy(villes[j], villes[j + 1]);
                strcpy(villes[j + 1], temp);
            }
        }
    }
    printf("[SUCCÈS] Les contacts ont été triés par ordre alphabétique (par nom).\n\n");
    afficherContacts(noms, prenoms, villes, nb);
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

void sauvegarderContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb) {
    FILE *fichier = fopen(NOM_FICHIER, "w");
    if (fichier == NULL) return;

    fprintf(fichier, "%d\n", nb);
    for (int i = 0; i < nb; i++) {
        fprintf(fichier, "%s %s %s\n", noms[i], prenoms[i], villes[i]);
    }
    fclose(fichier);
}

void chargerContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int *nb) {
    FILE *fichier = fopen(NOM_FICHIER, "r");
    if (fichier == NULL) {
        *nb = 0;
        return;
    }

    fscanf(fichier, "%d", nb);
    for (int i = 0; i < *nb; i++) {
        fscanf(fichier, "%s %s %s", noms[i], prenoms[i], villes[i]);
    }
    fclose(fichier);
}