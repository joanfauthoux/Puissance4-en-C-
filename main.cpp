/**  
 *  Nom du fichier : main.cpp 
 *  Contenu :
 *  Interface du TAD Grille2D contenant les déclarations des primitives d'un TAD simple permettant la gestion de grilles de jeux de plateau à 2 dimensions.
 *  Corps du TAD Grille2D permettant la gestion de grilles de jeux de plateau à 2 dimensions.
 *  Programme du jeu du morpion, utilisant le TAD Grille2D pour gérer la grille du jeu.
 *  Auteurs :  
 *  - Equipe 6, groupe TP 2
 *  - Membres : Fauthoux Joan ; Baroan Clément ; Sapplayrolles Samuel
 *  Déclaration :  à signer individuellement
 *  - Je soussigné.e, Fauthoux Joan, certifie que je suis co-auteur ci-dessous 
 *  - Je soussigné.e, Baroan Clément, certifie que je suis co-auteur ci-dessous 
 *  - Je soussigné.e, Samuel Sapplayrolles, certifie que je suis co-auteur ci-dessous 

 *  Observations à destination des enseignants :  
 *  Vous ajouterez ici toute information que vous souhaitez porter à la connaissance des enseignants (remarques sur votre travail, difficultés, points prévus mais non encore développés, ....)
*/

#include "grille2D.h"
using namespace std;

// Déclaration des sous-programmes
void J1joue(Grid& morpion, const char SYMBOLE_J1, unsigned short int tour, int SEUIL_EVALUATION, int& indicFinPartie);
// But : A partir d'une grille de morpion (morpion), permet au joueur1 de placer son symbole (SYMBOLE_J1) sur la grille, lors d'un certain tour. 
//Vérifie également si le joueur à gagné (SEUIL_EVALUATION, indicFinPartie)
void J2joue(Grid& morpion, const char SYMBOLE_J2, unsigned short int tour, int SEUIL_EVALUATION, int& indicFinPartie);
// But : A partir d'une grille de morpion (morpion), permet au joueur2 de placer son symbole (SYMBOLE_J2) sur la grille, lors d'un certain tour. 
//Vérifie également si le joueur à gagné (SEUIL_EVALUATION, indicFinPartie)

int main(){
    //Jeu du morpion

    //Création grille (taille, symbole case vide, symbole case cachée) >> (morpion)
    Grid morpion; //Grille du jeu du morpion
    const unsigned int TAILLE = 3; //Taille de la grille du morpion
    const char SYMBOLE_CASE_VIDE = '?'; //Symbole indiquant qu'une case est vide
    const char SYMBOLE_CASE_CACHEE = '-'; //Symbole indiquant qu'une case est cachée

    init(morpion, TAILLE, false, SYMBOLE_CASE_VIDE, SYMBOLE_CASE_CACHEE);

    //Initialiser éléments du jeu >> (symboleJ1, symboleJ2, tour, indicFinPartie)

    const char SYMBOLE_J1 = 'X'; // Symbole du joueur1
    const char SYMBOLE_J2 = 'O'; // Symbole du joueur2. 
    unsigned short int tour = 0; // Numéro de tour du jeu. On évalue les états gagnants à partir du tour n°3
    int indicFinPartie = -1;  // Indique l'état de la partie. =-1 partie en cours =1 fin de partie et joueur1 gagne =2 fin de partie et joueur2 gagne =0 fin de partie et égalité(pas de gagnant)
    const int SEUIL_EVALUATION = 3; // Numéro de tour à partir duquel on évalue si un joueur a aligné ses symboles, = 3 pour un jeu de morpion classique de 3 lignes et 3 colonnes.

    //morpion >> (Afficher grille)
    displayGrid(morpion);

    //(morpion, symboleJ1, symboleJ2, tour) >> Jouer >> (indicFinPartie)
    while(true){
        //(morpion, symboleJ1, symboleJ2, tour) >> Jouer un tour >> (tour, morpion, indicFinPartie)

        //(tour) >> gestion tours >> (tour)
        //(tour) >> incrémenter tour >> (tour)
        tour++;
        //(tour) >> afficher tour
        cout << "TOUR N" << tour << endl;

        J1joue(morpion, SYMBOLE_J1, tour, SEUIL_EVALUATION, indicFinPartie);

        if(indicFinPartie == 1){
            break;
        }

        //Grille de morpion pleine
        if(isFull(morpion)){
            indicFinPartie = 0;
            break;
        }

        J2joue(morpion, SYMBOLE_J2, tour, SEUIL_EVALUATION, indicFinPartie);

        if(indicFinPartie == 2){
            break;
        }
    }

    //(indicFinPartie) >> Afficher résultat partie

    if(indicFinPartie == 1){
        cout << "---- FIN DE PARTIE ---";
        cout << "Joueur 1 gagne";
    }else if(indicFinPartie == 2){
        cout << "---- FIN DE PARTIE ---";
        cout << "Joueur 2 gagne";
    }else if(indicFinPartie == 0){
        cout << "---- FIN DE PARTIE ---";
        cout << "match nul - grille pleine";
    }

    return 0;
}

void J1joue(Grid& morpion, const char SYMBOLE_J1, unsigned short int tour, int SEUIL_EVALUATION, int& indicFinPartie){

    //Initialisation des variables
    int ligneJ = 0; // Ligne de la case choisie par le joueur courant(joueur1 / joueur2 selon qui doit jouer)
    int colonneJ = 0; // Colonne de la case choisie par le joueur courant(joueur1 / joueur2 selon qui doit jouer)
    const unsigned short int TAILLE = morpion.length;

    //(morpion, symboleJ1) >> Joueur 1 joue >> (morpion, indicFinPartie)
    cout << "JOUEUR 1 JOUE : " << endl;
    
    //morpion >> Saisie-Verif >> ligneJ, colonneJ
    while(true){
        cout << "Saisir la position de la ligne : " << endl;
        cin >> ligneJ;

        cout << "Saisir la position de la colonne : " << endl;
        cin >> colonneJ;
        
        if(isValid(morpion, ligneJ, colonneJ) && isEmpty(morpion, morpion.grid[ligneJ][colonneJ])){
            break;
        }else{
            cout << "Huuum... la case est incorrecte..., recommencez !" << endl;
        }
    }

    //(ligneJ, colonneJ, morpion, SYMBOLE_J1) >> Placer symbole du joueur sur la grille >> (morpion)
    setCellContent(morpion.grid[ligneJ][colonneJ], SYMBOLE_J1);

    //(morpion) >> Afficher grille >> (ecran)
    displayGrid(morpion);

    if(tour >= SEUIL_EVALUATION){
        //(morpion, symboleJ1) >> Evaluer si joueur 1 gagnant >> (indicFinPartie)

        //Détecter un alignement sur les lignes / colonnes
        for(unsigned short int indiceCourant=0; indiceCourant <= TAILLE; indiceCourant++){
            if(detectRowAlignment(morpion, indiceCourant, SYMBOLE_J1, TAILLE)){
                indicFinPartie = 1;
            }
            if(detectColumnAlignment(morpion, indiceCourant, SYMBOLE_J1, TAILLE)){
                indicFinPartie = 1;
            }
        }
        //Détecter un alignement sur les diagonales
        if(detectAscendingAlignment(morpion, 2, 0, SYMBOLE_J1, TAILLE)){
            indicFinPartie = 1;
        }
        if(detectDescendingAlignment(morpion, 0, 0, SYMBOLE_J1, TAILLE)){
            indicFinPartie = 1;
        }
    }
}

void J2joue(Grid& morpion, const char SYMBOLE_J2, unsigned short int tour, int SEUIL_EVALUATION, int& indicFinPartie){
    //Initialisation des variables
    int ligneJ = 0; // Ligne de la case choisie par le joueur courant(joueur1 / joueur2 selon qui doit jouer)
    int colonneJ = 0; // Colonne de la case choisie par le joueur courant(joueur1 / joueur2 selon qui doit jouer)
    const unsigned short int TAILLE = morpion.length;

    //(morpion, symboleJ2) >> Joueur 2 joue >> (morpion, indicFinPartie)
    //(morpion) >> Saisie-Verif >> (ligneJ, colonneJ)
    cout << "JOUEUR 2 JOUE : " << endl;
    while(true){
        cout << "Saisir l'indice de la ligne : " << endl;
        cin >> ligneJ;

        cout << "Saisir l'indice de la colonne : " << endl;
        cin >> colonneJ;
        
        if(isValid(morpion, ligneJ, colonneJ) && isEmpty(morpion, morpion.grid[ligneJ][colonneJ])){
            break;
        }else{
            cout << "Huuum... la case est incorrecte..., recommencez !" << endl;
        }
    }

    //(ligneJ, colonneJ, morpion, SYMBOLE_J2) >> Placer symbole du joueur sur la grille >> (morpion)
    setCellContent(morpion.grid[ligneJ][colonneJ], SYMBOLE_J2);

    //(morpion) >> Afficher grille >> (ecran)
    displayGrid(morpion);

    if(tour >= SEUIL_EVALUATION){
        //(morpion, symboleJ2) >> Evaluer si joueur 2 gagnant >> (indicFinPartie)

        //Détecter un alignement sur les lignes / colonnes
        for(unsigned short int indiceCourant=0; indiceCourant <= TAILLE; indiceCourant++){
            if(detectRowAlignment(morpion, indiceCourant, SYMBOLE_J2, TAILLE)){
                indicFinPartie = 2;
            }
            if(detectColumnAlignment(morpion, indiceCourant, SYMBOLE_J2, TAILLE)){
                indicFinPartie = 2;
            }
        }
        //Détecter un alignement sur les diagonales
        if(detectAscendingAlignment(morpion, 2, 0, SYMBOLE_J2, TAILLE)){
            indicFinPartie = 2;
        }
        if(detectDescendingAlignment(morpion, 0, 0, SYMBOLE_J2, TAILLE)){
            indicFinPartie = 2;
        }
    }
} 
