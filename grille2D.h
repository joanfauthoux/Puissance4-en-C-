/**  
 *  Nom du fichier : grille2D.h 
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

#ifndef GRILLE2D_H
#define GRILLE2D_H

#include <iostream>
using namespace std;

//Taille maximale de la grille 
const unsigned short int MAX_GRID_LENGTH = 1000;

struct Cell{
        char content; //Contenu de la cellule
        bool hiddenCell; //Définis si la cellule est visible ou non
};

struct Grid{
        Cell grid[MAX_GRID_LENGTH][MAX_GRID_LENGTH]; //Grille du jeu 
        unsigned short int length; //Taille de la grille
        char hidden_cell_symbol = '-'; //Symbole contenu dans les cellules cachés
        char empty_cell_symbol = '?'; //Symbole contenu dans les cellules vides
};

/* -------------------------------
   Initialisations 
   ------------------------------*/

/**
 - But : 
     Si la taille (length) ou si la visibilité des cases (hiddenCell) est invalide, déclenche une exception avec un message d'erreur approprié, sinon
     Initialiser la grille (grid) avec une taille (length) et la visibilité des cellules (hiddenCell).

 - Paramètres : 
     -- grid : Une grille
     -- length : Taille de la grille 
     -- hiddenCell : Visibilité des cases lors de l'initialisation de la grille

 - Pré-conditions : 
      -- length doit être un entier positif inférieur à la taille maximale de la grille (MAX_GRID_LENGTH).
      -- hiddenCell doit être un booléen.
 */
void init(Grid& grid, unsigned int length, bool hiddenCell);

/**
 - But : 
     Si la taille (length) ou si la visibilité des cases (hiddenCell) est invalide, déclenche une exception avec un message d'erreur approprié, sinon
     Initialiser la grille (grid) avec une taille (length), la visibilité des cellules (hiddenCell), le symbole des cellules vides (emptyCellSymbol) et le symbole des cellules cachés (hiddenCell).
 
 - Paramètres : 
     -- grid : Une grille
     -- length : Taille de la grille 
     -- hiddenCell : Visibilité des cases lors de l'initialisation de la grille
     -- emptyCellSymbol : Symbole contenu dans les cellules vides
     -- hiddenCellSymbol : Symbole contenu dans les cellules cachés

 - Pré-conditions : 
      -- length doit être un entier positif.
      -- hiddenCell doit être un booléen.
 */
void init(Grid& grid, unsigned int length, bool hiddenCell, char emptyCellSymbol, char hiddenCellSymbol);

/**
 - But : 
     Si la colonne (column) ou si la ligne (row) est invalide, déclenche une exception avec un message d'erreur approprié, sinon
     Initialiser une cellule dans la grille à une position (column, row), une valeur (value) et une visibilité (hiddenCell).

 - Paramètres : 
     -- grid : Une grille
     -- column : Indice de la colonne
     -- row : Indice de la ligne
     -- hiddenCell : Visibilité de la cellule
     -- content : Contenu de la cellule

 - Pré-conditions :
      -- column et row doivent être des indices valides dans la grille.
 */
void init(Grid& grid, int column, int row, bool hiddenCell, char content);

/* ---------------------------------------------------------------------------------------
   Getters et setters (primitives de bas niveau) 
   -------------------------------------------------------------------------------------*/ 

/*--SETTERS DE GRILLE--*/

/**
 - But : 
     Si la taille (length) est invalide, déclenche une exception avec un message d'erreur approprié, sinon
     Définir la taille (length) d'une grille (grid) 
 
 - Paramètres : 
     -- grid : Une grille
     -- length : Taille de la grille

 - Pré-conditions : 
      -- length doit être un entier positif.
 */
void setLength(Grid& grid, unsigned int length);

/*--SETTERS DE CELLULE--*/

/**
 - But : Définir le contenu (content) d'une cellule (cell) .

 - Paramètres : 
    -- cell : Une cellule
    -- caract : Symbole 
 */
void setCellContent(Cell& cell, char caract);

/*--GETTERS DE CELLULE--*/

/**
 - But :  Retourner le contenu (content) d'une cellule (cell)

 - Paramètres : 
    - cell : Une cellule
 */
char getCellContent(const Cell& cell);

/* ---------------------------------------------------------------------------------------
   MODIFICATEURS & OBSERVATEURS
   -------------------------------------------------------------------------------------*/ 

/*--MODIFICATEURS DE GRILLE--*/

/**
 - But : Effacer le contenu de la grille et insérer dans toutes les cellules le symbole vide.
 
 - Paramètres : 
    -- grid : Une grille

 - Post-conditions :
      -- L'ensembles des cellules de la grille ont leur champ content égal à empty_cell_symbol
 */
void clearGrid(Grid& grid);

/*--MODIFICATEURS DE CELLULE--*/

/**
 - But : 
    Si visibility est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Définir la visibilité (visibility) d'une cellule (cell)

 - Paramètres : 
    -- cell : Une cellule
    -- visibility : Vrai si la cellule est visible, sinon Faux
 
 - Pré-conditions :
      -- visibility doit être un booléen
 */
void hideCell(Cell& cell, bool visibility);

/*--OBSERVATEURS DE GRILLE--*/

/**
 - But : 
    Si la valeur de sortie est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Si le symbole est présent dans la grille, retourner True, sinon renvoyer Faux. 

 - Paramètres : 
    -- grid : Une grille
    -- symbol : Un caractère

 - Post-conditions : La valeur de sortie doit être true ou false
 */
bool includeValue(Grid& grid, char symbol);

/**
 - But : 
    Si la valeur de sortie est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Retourner le nombre d'occurrence d'un symbole (symbol) dans une grille (grid)

 - Paramètres : 
    -- grid : Une grille
    -- symbol : Un caractère

 - Post-conditions : La valeur de sortie doit être comprise entre 0 et MAX_GRID_LENGTH * MAX_GRID_LENGTH
 */
unsigned short int countOccurrence(Grid& grid, char symbol);

/*--OBSERVATEUR DE CELLULE--*/

/**
 - But : 
    Si la valeur de sortie est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Vider le contenu d'une cellule (cell) et ajouter dans le contenu le symbole de la cellule vide
 
 - Paramètres : 
    -- cell : Une cellule
 
 - Post-conditions :
      -- Le contenu de la cellule est le symbole empty_cell_symbol
 */
void clearCell(Grid& grid, Cell& cell);

/**
 - But : 
    Si l'indice de la colonne est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Si le nombre d'occurences est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Retourner Vrai si un alignement d'un symbole (symbol) dans une colonne (column) dans une grille (grid) est présent, sinon Faux
 
 - Paramètres : 
    -- grid : Une grille
    -- column : Indice de la colonne
    -- symbol : Caractère
    -- occurences : Nombre d'occurence du symbole pour détecter un alignement
 
 - Pré-conditions : 
   -- column doit être compris entre 0 et MAX_GRID_LENGTH
   -- occurences doit être compris entre 2 et MAX_GRID_LENGTH
 */  
bool detectColumnAlignment(const Grid& grid, int column, char symbol, unsigned short int occurences);

/**
 - But :
    Si l'indice de la ligne est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Si le nombre d'occurences est invalide, déclenche une exception avec un message d'erreur approprié, sinon 
    Retourner Vrai si un alignement de valeur (value) dans une ligne (row) dans une grille (grid) est présent, sinon Faux

 - Paramètres : 
    -- grid : Une grille
    -- row : Indice de la ligne
    -- symbol : Caractère
    -- occurences : Nombre d'occurence du symbole pour détecter un alignement

 - Pré-conditions : 
   -- row doit être compris entre 0 et MAX_GRID_LENGTH
   -- occurences doit être compris entre 2 et MAX_GRID_LENGTH
 */  
bool detectRowAlignment(const Grid& grid, int row, char symbol, unsigned short int occurences);

/**
 - But : 
    Si l'indice de la ligne est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Si l'indice de la colonne est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Si le nombre d'occurences est invalide, déclenche une exception avec un message d'erreur approprié, sinon 
    Retourner Vrai si un alignement de valeur (value) dans une diagonale descendante (row, column) dans une grille (grid) est présent, sinon Faux

 - Paramètres : 
    -- grid : Une grille
    -- row : Indice de la ligne
    -- column : Indice de la colonne
    -- symbol : Caractère
    -- occurences : Nombre d'occurence du symbole pour détecter un alignement

 - Pré-conditions : 
   -- row doit être compris entre 0 et MAX_GRID_LENGTH
   -- column doit être compris entre 0 et MAX_GRID_LENGTH
   -- symbol doit être un caractère valide
 */  
bool detectDescendingAlignment(const Grid& grid, int row, int column, char symbol, unsigned short int occurences);

/**
 - But : 
    Si l'indice de la ligne est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Si l'indice de la colonne est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Si le nombre d'occurences est invalide, déclenche une exception avec un message d'erreur approprié, sinon 
    Retourner Vrai si un alignement de valeur (value) dans une diagonale ascendante (row, column) dans une grille (grid) est présent, sinon Faux

 - Paramètres : 
    -- grid : Une grille
    -- row : Indice de la ligne
    -- column : Indice de la colonne
    -- symbol : Caractère
    -- occurences : Nombre d'occurence du symbole pour détecter un alignement

 - Pré-conditions : 
   -- row doit être compris entre 0 et MAX_GRID_LENGTH
   -- column doit être compris entre 0 et MAX_GRID_LENGTH
   -- symbol doit être un caractère valide
 */  
bool detectAscendingAlignment(const Grid& grid, int row, int column, char symbol, unsigned short int occurences);

/* --------------
   Primitives de comparaison 
   -------------*/

/*--COMPARATEUR DE GRILLE--*/

/**
 - But : Retourne Vrai si la grille (grid) est vide sinon Faux

 - Paramètres : 
    -- grid : Une grille
 */   
bool isEmpty(const Grid& grid);

/**
 - But : Retourne Vrai si la grille (grid) est vide sinon Faux

 - Paramètres : 
    -- grid : Une grille
 */   
bool isEmptyRow(const Grid& grid, int row);

/**
 - But : Retourne Vrai si la grille (grid) est vide sinon Faux

 - Paramètres : 
    -- grid : Une grille
 */   
bool isEmptyColumn(const Grid& grid, int column);

/** 
 - But : Retourne Vrai si la grille (grid) est pleine sinon Faux

 - Paramètres : 
    -- grid : Une grille
 */   
bool isFull(const Grid& grid); 

/**
 - But : 
    Si l'indice de la colonne est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Retourne Vrai si la ligne (column) d'une grille (grid) est pleine sinon Faux

 - Paramètres : 
    -- grid : Une grille
    -- column : Indice de la colonne

 - Pré-conditions : 
   -- column doit être une coordonnée valide
 */   
bool isFullColumn(const Grid& grid, int column);

/**
 - But : 
    Si l'indice de la ligne est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Retourne Vrai si la ligne (row) d'une grille (grid) est pleine sinon Faux

 - Paramètres : 
    -- grid : Une grille
    -- row : Indice de la ligne

  - Pré-conditions : 
   -- row doit être une coordonnée valide
 */  
bool isFullRow(const Grid& grid, int row);

/**
 - But : 
    Si l'indice de la ligne est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Si l'indice de la colonne est invalide, déclenche une exception avec un message d'erreur approprié, sinon
    Retourne Vrai si les coordonnées (row, column) dans une grille (grid) sont valides sinon Faux
  
 - Paramètres : 
    -- grid : Une grille
    -- row : Indice de la ligne
    -- column : Indice de la colonne

 - Pré-conditions : 
   -- row doit être une coordonnée valide
   -- column doit être une coordonnée valide
 */  
bool isValid(const Grid& grid, int row, int column);

/**
 - But : Retourne Vrai si une grille (grid) est visible sinon Faux

 - Paramètres : 
    -- grid : Une grille
 */  
bool isVisible(const Grid& grid);

/*--COMPARATEUR DE CELLULE--*/

/**
 - But : Retourne Vrai si le contenu (content) d'une cellule (cell) est visible sinon Faux
        Une cellule est caché lorsque son champ content contient le caractère hidden_cell_symbol

 - Paramètres : 
    -- cell : Une cel
 */  
bool isVisible(const Cell& cell);

/**
 - But : Retourne Vrai si si le contenu (content) d'une cellule (cell) est vide sinon Faux
         Une cellule est vide lorsque son champ content contient le caractère empty_cell_symbol

 - Paramètres : 
    -- cell : Une cellule
 */   
bool isEmpty(const Grid& grid, const Cell& cell);


/* --------------
   Entrés / Sorties 
   ------------------*/

/**
 - But : Afficher la grille (grid) à l'écran

  - Paramètres : 
    -- grid : Une grille
 */  
void displayGrid(const Grid& grid);

/**
 - But : Génère une exception invalid_argument accompagnée du texte indiquant la nature de l'erreur
 - Pré-conditions :
     -- Aucune
 - Résultat (quand exécution normale):
     -- néant
 - Remarques :
     -- L'appel de cette primitive provoquera l'arrêt de l'exécution du programme appelant.
*/
void genererException(const string& detailException);

#endif