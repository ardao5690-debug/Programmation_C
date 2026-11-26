
int main(void) {
    printf("===================================\n");
    printf("   SPRINT C4 : CHAÎNES DE CARACTÈRES\n");
    printf("===================================\n\n");

    // ==========================================
    // Exercice 1 & 2 : Affichage et Saisie (Simulation)
    // ==========================================
    printf("--- Exercices 1 et 2 : Prénom ---\n");
    char prenom[30] = "Arda";
    printf("Prénom stocké : %s\n\n", prenom);

    // ==========================================
    // Exercice 3 : Longueur (strlen)
    // ==========================================
    printf("--- Exercice 3 : Longueur avec strlen() ---\n");
    printf("La longueur du prénom \"%s\" est de %lu caractères.\n\n", prenom, strlen(prenom));

    // ==========================================
    // Exercice 4 : Copie (strcpy)
    // ==========================================
    printf("--- Exercice 4 : Copie de chaîne (strcpy) ---\n");
    char copie_prenom[30];
    strcpy(copie_prenom, prenom);
    printf("Chaîne originale : %s\n", prenom);
    printf("Chaîne copiée : %s\n\n", copie_prenom);

    // ==========================================
    // Exercice 5 : Concaténation (strcat)
    // ==========================================
    printf("--- Exercice 5 : Concaténation (strcat) ---\n");
    char nom_complet[60] = "Arda ";
    char nom_famille[] = "Dupont";
    strcat(nom_complet, nom_famille);
    printf("Nom complet assemblé : %s\n\n", nom_complet);

    // ==========================================
    // Exercice 6 : Comparaison (strcmp)
    // ==========================================
    printf("--- Exercice 6 : Comparaison (strcmp) ---\n");
    char ref_prenom[] = "Arda";
    if (strcmp(prenom, ref_prenom) == 0) {
        printf("Les prénoms \"%s\" et \"%s\" sont identiques.\n\n", prenom, ref_prenom);
    } else {
        printf("Les prénoms sont différents.\n\n");
    }

    // ==========================================
    // Exercice 9 : Inverser l'affichage d'un mot
    // ==========================================
    printf("--- Exercice 9 : Affichage inversé ---\n");
    char mot[] = "Bonjour";
    int longueur = strlen(mot);
    printf("Mot original : %s\n", mot);
    printf("Mot inversé : ");
    for (int i = longueur - 1; i >= 0; i--) {
        printf("%c", mot[i]);
    }
    printf("\n\n");

    // ==========================================
    // Défi : Carnet de contacts
    // ==========================================
    printf("--- Défi : Carnet de contacts ---\n");
    char contact_nom[30] = "Dupont";
    char contact_prenom[30] = "Alice";
    char contact_ville[30] = "Bruxelles";
    char contact_tel[20] = "0412345678";

    printf("=============================\n");
    printf("     CARNET DE CONTACTS      \n");
    printf("=============================\n");
    printf("Nom      : %s\n", contact_nom);
    printf("Prénom   : %s\n", contact_prenom);
    printf("Ville    : %s\n", contact_ville);
    printf("Téléphone: %s\n", contact_tel);
    printf("=============================\n");

    return 0;
}