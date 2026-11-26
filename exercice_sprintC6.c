/* ==========================================================
 * SPRINT C6 : Les fichiers en C
 * Mini carnet d'adresses avec sauvegarde et chargement automatiques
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
void sauvegarderContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb);
void chargerContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int *nb);

int main(void) {
    char noms[MAX_CONTACTS][TAILLE_STR];
    char prenoms[MAX_CONTACTS][TAILLE_STR];
    char villes[MAX_CONTACTS][TAILLE_STR];
    int nbContacts = 0;

    // Chargement automatique des contacts au démarrage
    chargerContacts(noms, prenoms, villes, &nbContacts);

    int choix;

    printf("===================================\n");
    printf("   SPRINT C6 : GESTION DES FICHIERS  \n");
    printf("===================================\n\n");

    do {
        afficherMenu();
        printf("Votre choix : ");
        scanf("%d", &choix);
        while (getchar() != '\n'); // Vider le tampon

        switch(choix) {
            case 1: // Ajouter un contact
                ajouterContact(noms, prenoms, villes, &nbContacts);
                break;

            case 2: // Afficher les contacts
                afficherContacts(noms, prenoms, villes, nbContacts);
                break;

            case 3: // Sauvegarder manuellement
                sauvegarderContacts(noms, prenoms, villes, nbContacts);
                break;

            case 4: // Charger manuellement
                chargerContacts(noms, prenoms, villes, &nbContacts);
                break;

            case 0: // Quitter (avec sauvegarde automatique)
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
    printf("3. Sauvegarder dans le fichier\n");
    printf("4. Charger depuis le fichier\n");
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

void sauvegarderContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int nb) {
    FILE *fichier = fopen(NOM_FICHIER, "w"); // Mode écriture ("w")
    
    if (fichier == NULL) {
        printf("Erreur : Impossible d'ouvrir le fichier pour la sauvegarde.\n\n");
        return;
    }

    // On écrit d'abord le nombre de contacts
    fprintf(fichier, "%d\n", nb);

    // Puis chaque contact ligne par ligne
    for (int i = 0; i < nb; i++) {
        fprintf(fichier, "%s %s %s\n", noms[i], prenoms[i], villes[i]);
    }

    fclose(fichier); // Toujours fermer le fichier !
    printf("[SUCCÈS] Contacts sauvegardés dans \"%s\".\n\n", NOM_FICHIER);
}

void chargerContacts(char noms[][TAILLE_STR], char prenoms[][TAILLE_STR], char villes[][TAILLE_STR], int *nb) {
    FILE *fichier = fopen(NOM_FICHIER, "r"); // Mode lecture ("r")

    if (fichier == NULL) {
        printf("[INFO] Aucun fichier de sauvegarde trouvé. Démarrage avec un carnet vide.\n\n");
        *nb = 0;
        return;
    }

    fscanf(fichier, "%d", nb);

    for (int i = 0; i < *nb; i++) {
        fscanf(fichier, "%s %s %s", noms[i], prenoms[i], villes[i]);
    }

    fclose(fichier);
    printf("[SUCCÈS] %d contacts chargés depuis \"%s\".\n\n", *nb, NOM_FICHIER);
}