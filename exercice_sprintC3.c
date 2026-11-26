
#include <stdio.h>

int main(void) {
    printf("===================================\n");
    printf("   SPRINT C3 : LES TABLEAUX        \n");
    printf("===================================\n\n");

    // ==========================================
    // Exercice 1 & 3 & 4 : Somme et Moyenne d'un tableau
    // ==========================================
    printf("--- Exercices 1, 3 et 4 : Somme et Moyenne ---\n");
    int notes[5] = {12, 15, 18, 10, 16};
    int somme = 0;
    
    printf("Notes du tableau : ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", notes[i]);
        somme += notes[i];
    }
    float moyenne = (float)somme / 5.0f;
    printf("\nSomme totale : %d\n", somme);
    printf("Moyenne générale : %.2f\n\n", moyenne);

    // ==========================================
    // Exercice 5 & 6 : Maximum et Minimum
    // ==========================================
    printf("--- Exercices 5 et 6 : Max et Min ---\n");
    int max = notes[0];
    int min = notes[0];

    for (int i = 1; i < 5; i++) {
        if (notes[i] > max) {
            max = notes[i];
        }
        if (notes[i] < min) {
            min = notes[i];
        }
    }
    printf("Meilleure note (Maximum) : %d\n", max);
    printf("Moins bonne note (Minimum) : %d\n\n", min);

    // ==========================================
    // Exercice 7 : Compter les notes >= 10
    // ==========================================
    printf("--- Exercice 7 : Compter les réussites ---\n");
    int c_reussite = 0;
    for (int i = 0; i < 5; i++) {
        if (notes[i] >= 10) {
            c_reussite++;
        }
    }
    printf("Nombre d'élèves avec 10 ou plus : %d\n\n", c_reussite);

    // ==========================================
    // Exercice 9 : Inverser l'ordre d'affichage
    // ==========================================
    printf("--- Exercice 9 : Affichage inversé ---\n");
    printf("Du dernier au premier : ");
    for (int i = 4; i >= 0; i--) {
        printf("%d ", notes[i]);
    }
    printf("\n\n");

    // ==========================================
    // Défi : Gestionnaire de notes (Menu interactif)
    // ==========================================
    printf("--- Défi : Gestion des notes ---\n");
    int choix = 2; // Simulation d'un choix de menu (ex: afficher les notes)
    
    printf("=============================\n");
    printf("       GESTION DES NOTES     \n");
    printf("=============================\n");
    printf("1. Encoder les notes\n");
    printf("2. Afficher les notes\n");
    printf("3. Calculer la moyenne\n");
    printf("4. Afficher la meilleure note\n");
    printf("5. Afficher la moins bonne note\n");
    printf("0. Quitter\n");
    printf("-----------------------------\n");
    printf("Choix automatique simulé : %d\n", choix);

    switch(choix) {
        case 1:
            printf("Saisie des notes activée.\n");
            break;
        case 2:
            printf("Liste des notes : ");
            for (int i = 0; i < 5; i++) {
                printf("%d ", notes[i]);
            }
            printf("\n");
            break;
        case 3:
            printf("Moyenne calculée : %.2f\n", moyenne);
            break;
        case 4:
            printf("Meilleure note : %d\n", max);
            break;
        case 5:
            printf("Moins bonne note : %d\n", min);
            break;
        case 0:
            printf("Fermeture.\n");
            break;
        default:
            printf("Choix invalide.\n");
    }
    printf("===================================\n");

    return 0;
}