#include <stdio.h>
#include <stdbool.h>


/* ***********************************************************************
 * Action placer_pion qui placera dans le plateau le pion du joueur      *
 * Données :                                                             *
 *    joueur : entier : 0 pour le joueur O et 1 pour le joueur X         *
 * Données / Résultat :                                                  *
 *    plateau : matrice d entiers : représente le plateau de jeu         *
 *    victoire : pointeur booléen                                                 *
 * Locales :                                                             *
 *    ligne : pointeur entier                                                     *
 *    colonne :  pointeur entier                                                  *
 * **********************************************************************/


void placer_pion(int joueur,int plateau[19][19],int *ligne, int *colonne,bool *victoire){
    printf("Veuillez saisir les coordonnées de la case sur laquelle vous voulez placer votre pion (ligne,colonne) \n");
    scanf("%d,%d",ligne,colonne);
    /*Test si le joueur abandonne la partie*/
    if (*ligne==0 && *colonne==0){
        /*La partie est terminée*/
        *victoire = true;
    }
    /*Test si les coordonnées entrées par le joueur sont invalides et si la case du plateau n'est pas libre*/
    if (((*ligne>=20) || (*ligne<=0) || (*colonne<=0) || (*colonne>=20) || (plateau[*ligne-1][*colonne-1]!=-1))&& !(*victoire)) {
        printf("Erreur dans les coordonnées \n");
        /*Si les coordonnées sont incorrectes on redemande au joueur des coordonnées*/
        placer_pion(joueur,plateau,ligne,colonne,victoire);

    }
    /*Sinon on place le pion du joueur sur le plateau*/
    else {
        if (joueur==0){
            plateau[*ligne-1][*colonne-1]=0;
        }
        else {
            plateau[*ligne-1][*colonne-1]=1;
        }
    }
}




/************************************************************************
 * Action affichage_plateau : afficher le plateau de jeu                *
 * Données :                                                            *
 *    plateau : matrice d'entiers : représente le plateau de jeu        *
************************************************************************/

void affichage_plateau (int plateau[19][19]){
    /*Affichage des indices de ligne*/
    printf("  ");
    for (int i=0;i<9;i++){
        printf(" %d ",i+1);
    }
    for (int i=9;i<19;i++){
        printf("%d ",i+1);
    }
    printf("\n");
    for (int i=0; i<19; i++) {
        /*Affichage des indices de colonne*/
        if (i<9){
            printf("%d  ",i+1);
        }
        else {
            printf("%d ",i+1);
        }
        /*Affichage des cases du plateau*/
        for (int j=0; j<19; j++){
            if (plateau[i][j]==0){
                printf ("O  ");
            }
            if (plateau[i][j]==1) {
                printf("X  ");
            }
            if (plateau[i][j]==-1) {
                printf (".  ");
            }
        }
        printf("\n");
    }

}




/* *******************************************************************************************
 * Action test_prise : qui augmente le nombre de prises du joueur si il en a effectué        *
 * Données :                                                                                 *
 *    joueur : entier : 0 pour le joueur O et 1 pour le joueur X                             *
 *    l : entier : ligne du pion placé                                                       *
 *    c : entier : colonne du pion placé                                                     *
 * Données / Résultat :                                                                      *
 *    plateau : matrice d'entiers : représente le plateau de jeu                             *
 *    compteur : entier : nombre de prises effectuées par le joueur                          *
 * ******************************************************************************************/

void test_prise (int joueur, int l, int c, int plateau[19][19], int compteur[2]){
    /*initialisation de l'adversaire*/
    int adversaire;
    if (joueur==0){
        adversaire=1;
    }
    else {
        adversaire=0;
    }
    /*tests pour les prises sur les diagonales*/
    /*incrémentation du compteur pour chaque prise effectuée*/

    /*en haut à gauche*/
    if (l>3 && c>3 && (plateau[l-2][c-2]==adversaire) && (plateau[l-3][c-3]==adversaire) && (plateau[l-4][c-4]==joueur)){
        plateau[l-2][c-2]=-1;
        plateau[l-3][c-3]=-1;
        compteur[joueur] += 2;
    }
    /*en haut à droite*/
    if (l>3 && c<16 && (plateau[l-2][c]==adversaire) && (plateau[l-3][c+1]==adversaire) && (plateau[l-4][c+2]==joueur)){
        plateau[l-2][c]=-1;
        plateau[l-3][c+1]=-1;
        compteur[joueur] += 2;
    }
    /*en bas à gauche*/
    if (l<16 && c>3 && (plateau[l][c-2]==adversaire) && (plateau[l+1][c-3]==adversaire) && (plateau[l+2][c-4]==joueur)){
        plateau[l][c-2]=-1;
        plateau[l+1][c-3]=-1;
        compteur[joueur] += 2;
    }
    /*en bas à droite*/
    if (l<16 && c<16 && (plateau[l][c]==adversaire) && (plateau[l+1][c+1]==adversaire) && (plateau[l+2][c+2]==joueur)){
        plateau[l][c]=-1;
        plateau[l+1][c+1]=-1;
        compteur[joueur] += 2;
    }

    /*tests pour les prises sur les lignes et colonnes*/
    /*incrémentation du compteur pour chaque prise effectuée*/

    /*tests sur la ligne à gauche*/
    if (c>3 && (plateau[l-1][c-2]==adversaire) && (plateau[l-1][c-3]==adversaire) && (plateau[l-1][c-4]==joueur)){
        plateau[l-1][c-2]=-1;
        plateau[l-1][c-3]=-1;
        compteur[joueur] += 2;
    }
    /*tests sur la ligne à droite*/
    if (c<16 && (plateau[l-1][c]==adversaire) && (plateau[l-1][c+1]==adversaire) && (plateau[l-1][c+2]==joueur)){
        plateau[l-1][c]=-1;
        plateau[l-1][c+1]=-1;
        compteur[joueur] += 2;
    }
    /*tests sur la colonne en haut*/
    if (l>3 && (plateau[l-2][c-1]==adversaire) && (plateau[l-3][c-1]==adversaire) && (plateau[l-4][c-1]==joueur)){
        plateau[l-2][c-1]=-1;
        plateau[l-3][c-1]=-1;
        compteur[joueur] += 2;
    }
    /*tests sur la colonne en bas*/
    if (l<16 && (plateau[l][c-1]==adversaire) && (plateau[l+1][c-1]==adversaire) && (plateau[l+2][c-1]==joueur)){
        plateau[l][c-1]=-1;
        plateau[l+1][c-1]=-1;
        compteur[joueur] += 2;
    }
}











/***********************************************************
 *Fonction test_horizontale qui renvoie un booléen         *
 *Données : tableau : matrice d'entiers ;                  *
 *joueur : entier                                          *
 * l,c : entiers : ligne et colonne                        *
 ***********************************************************/

bool test_horizontale(int plateau[19][19],int joueur,int c,int l){
    /*initialisation des 2 variables locales (i qui sera pour la boucle et count le compteur de pions alignés) à 1*/
    int count = 1;
    int i=1;
    while (c-1 + i < 19 && plateau[l-1][c-1 + i] == joueur){  /*test alignement vers la droite */
        count++;
        i++;
        }
        i=1;
    while (c-1 - i >= 0 && plateau[l-1][c-1 - i] == joueur){  /*test alignement vers la gauche*/
        count++;
        i++;
        }
    if (count>= 5) return true;   /*retourne vrai si alignement de 5 ou plus */
    else return false;
}


/***********************************************************
 *Fonction test_verticale qui renvoie un booléen           *
 *Données : tableau : matrice d'entiers ;                  *
 *joueur : entier                                          *
 * l,c : entiers : ligne et colonne                        *
 ***********************************************************/

bool test_vertical(int plateau[19][19], int joueur, int c, int l) {
    /*initialisation des 2 variables locales (i qui sera pour la boucle et count le compteur de pions alignés) à 1*/
    int count = 1;
    int i=1;
    while (l-1 + i < 19 && plateau[l-1 + i][c-1] == joueur){ /*test alignement vers le bas*/
        count++;
        i++;
        }
    i=1;
    while (l-1 - i >= 0 && plateau[l-1 - i][c-1] == joueur){  /*test alignement vers le haut*/
        count++;
        i++;
        }
    if (count>= 5) return true;  /*retourne vrai si alignement de 5 ou plus */
    else return false;
}


/***********************************************************
 *Fonction test_diag1 qui renvoie un booléen               *
 *Données : tableau : matrice d entiers ;                  *
 *joueur : entier                                          *
 * l,c : entiers : ligne et colonne                        *
 ***********************************************************/

bool test_diag1(int plateau[19][19], int joueur, int c, int l) {
    /*initialisation des 2 variables locales (i qui sera pour la boucle et count le compteur de pions alignés) à 1*/
    int count = 1;
    int i=1;
    while (l-1 + i < 19 && c-1 + i < 19 && plateau[l-1 + i][c-1 + i] == joueur){ /*test alignement direstcion en bas à droite*/
        count++;
        i++;
    }
    i=1;
    while (l-1 - i >= 0 && c-1 - i >= 0 && plateau[l-1 - i][c-1 - i] == joueur){ /*test alignement direction en haut à gauche*/
        count++;
        i++;
    }
    if (count>= 5) return true; /*retourne vrai si alignement de 5 ou plus */
    else return false;
}


/***********************************************************
 *Fonction test_diag2 qui renvoie un booléen               *
 *Données : tableau : matrice d'entiers ;                  *
 *joueur : entier                                          *
 * l,c : entiers : ligne et colonne                        *
 ***********************************************************/

bool test_diag2(int plateau[19][19], int joueur, int c, int l) {
    /*initialisation des 2 variables locales (i qui sera pour la boucle et count le compteur de pions alignés) à 1*/
    int count = 1;
    int i=1;
    while (l-1 - i >= 0 && c-1 + i < 19 && plateau[l-1 - i][c-1 + i] == joueur){ /*test alignement direction en haut à droite*/
        count++;
        i++;
        }
    i=1;
    while (l-1 + i < 19 && c-1 - i >= 0 && plateau[l-1 + i][c-1 - i] == joueur){ /*test alignement direction en bas à gauche*/
        count++;
        i++;
        }
    if (count>= 5) return true;
    else return false;
}
















/************************************************************************
* Fonction principale                                                   *
************************************************************************/
int main (){
    /*initialisation des variables*/
    int plateau [19][19];
    int joueur=0;   /*joueur 0  qui commence*/
    int ligne,colonne;
    bool victoire=false;
    int compteur[2];
    compteur[0]=0;
    compteur[1]=0;

    /*Initialisation du plateau de jeu*/
    for (int i=0; i<19; i++){
        for (int j=0; j<19; j++){
            plateau[i][j] = -1;
        }
    }
    /*premier affichage du plateau vide*/
    affichage_plateau(plateau);

    /*Jeu*/
    while (compteur[0]!=10 && compteur[1]!=10 && !victoire){   /*boucle qui se repete tant qu il y a pas de victoire*/
        placer_pion(joueur,plateau,&ligne,&colonne,&victoire); /*le joueur tente de place un pion ou abandonne*/
        /*on changer de joueur si le joueur à abandonner pour afficher correctement le vainqueur*/
        if (victoire&& joueur==0){
            joueur=1;
            printf("Abandon du joueur des O\n");
        }
        if (victoire&& joueur==1){
            joueur=0;
            printf("Abandon du joueur des X\n");
        }
        /*test si il ya un alignement */
        if ( (test_vertical(plateau,joueur,colonne,ligne)==true) || (test_horizontale(plateau,joueur,colonne,ligne)==true) || (test_diag1(plateau,joueur,colonne,ligne)==true)|| (test_diag2(plateau,joueur,colonne,ligne)==true)){
            victoire=true;
        }
        /*test si il y a des prises*/
        test_prise(joueur,ligne,colonne,plateau,compteur);
        /*affichage du plateau après les tests d' alignement et prises*/
        affichage_plateau(plateau);
        /*affichage du compteur*/
        printf("Le joueur O a %d prises.\n",compteur[0]);
        printf("Le joueur X a %d prises.\n\n",compteur[1]);
        /*message de victoire si il y a victoire d’un joueur*/
        if (compteur[0]==10){
            victoire = true;
        }
        if (compteur[1]==10){
            victoire = true;
        }
        if (victoire) {
            if (joueur==1){
                printf("Le joueur des X a gagné !\n");
            }
            else {
                printf("Le joueur des O a gagné !\n");
            }
        }
        /*boucle pour changer de joueur*/
        if (joueur==0){
            joueur = 1;
        }
        else joueur=0;
    }

    return 0;
}




