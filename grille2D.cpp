/**  
 *  Nom du fichier : grille2D.cpp 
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

#include <iostream>
#include "grille2D.h"
using namespace std;

/* -------------------------------
   Initialisations 
   ------------------------------*/

void init(Grid& grid, unsigned int length, bool hiddenCell){

    //Initialiser la taille de la grille
    grid.length = length;

    //Initialiser les cellules
    for (unsigned short int row = 0; row < length; ++row) {
        for (unsigned short int column = 0; column < length; ++column) {
            init(grid, column, row, hiddenCell, grid.empty_cell_symbol);
            //grid.grid[row][column].content = grid.empty_cell_symbol;
            //grid.grid[row][column].hiddenCell = hiddenCell;
        }
    }
}

void init(Grid& grid, unsigned int length, bool hiddenCell, char emptyCellSymbol, char hiddenCellSymbol){
   grid.hidden_cell_symbol = hiddenCellSymbol;
   grid.empty_cell_symbol = emptyCellSymbol;
   init(grid, length, hiddenCell);
}

void init(Grid& grid, int column, int row, bool hiddenCell, char content){

   if (!isValid(grid, row, column)) {
        genererException("Les indices de ligne ou de colonne sont invalide.");
        return; 
    }

    grid.grid[row][column].content = content;
    grid.grid[row][column].hiddenCell = hiddenCell;
}

/* ---------------------------------------------------------------------------------------
   Getters et setters (primitives de bas niveau) 
   -------------------------------------------------------------------------------------*/ 

/*--SETTERS DE GRILLE--*/

void setLength(Grid& grid, unsigned int length){
   if(length <= 0){
      genererException("La taille de la grille est invalide");
      return;
   }

   grid.length = length;
}

/*--SETTERS DE CELLULE--*/

void setCellContent(Cell& cell, char caract){
   cell.content = caract;
}

/*--GETTERS DE CELLULE--*/

char getCellContent(const Cell& cell){
   return cell.content;
}

/* ---------------------------------------------------------------------------------------
   MODIFICATEURS & OBSERVATEURS
   -------------------------------------------------------------------------------------*/ 

/*--MODIFICATEURS DE GRILLE--*/

void clearGrid(Grid& grid) {
    for (unsigned int row = 0; row < grid.length; ++row) {
        for (unsigned int column = 0; column < grid.length; ++column) {
            grid.grid[row][column].content = grid.empty_cell_symbol;
        }
    }
}

/*--MODIFICATEURS DE CELLULE--*/

bool includeValue(Grid& grid, char symbol){

   //Initialiser les variables
   unsigned short int rowIndex;
   bool isFound;
   unsigned short int columnIndex;

   //Initialiser la recherche
   rowIndex = 0;
   isFound = false;

   //Parcourir les lignes de la grille
   do{
      //Initialiser le parcours des colonnes
      columnIndex = 0;

      //Parcourir les colonnes
      do{
         //Vérifier si l'élément est trouvé
         if(grid.grid[rowIndex][columnIndex].content == symbol){
            isFound = true;
            break;
         }

         //Passer à la colonne suivante
         columnIndex++;
      }while(columnIndex < grid.length);

      //Vérifier si l'élément est trouvé
      if(isFound){
         break;
      }

      //Passer à la ligne suivante
      rowIndex++;
   }while(rowIndex < grid.length);
   
   //Retourner le résultat
   return isFound;
}

void hideCell(Cell& cell, bool visibility){
   cell.hiddenCell = false;
}

/*--OBSERVATEURS DE GRILLE--*/

unsigned short int countOccurrence(Grid& grid, char symbol){
   
   //Initialiser les variables
   unsigned short int rowIndex;
   unsigned short int count;
   unsigned short int columnIndex;

   //Initialiser la recherche
   rowIndex = 0;
   count = 0;

   //Parcourir les lignes de la grille
   do{
      //Initialiser le parcours des colonnes
      columnIndex = 0;

      //Parcourir les colonnes
      do{
         //Vérifier si l'élément est trouvé
         if(grid.grid[rowIndex][columnIndex].content == symbol){
            count++;
         }
         //Passer à la colonne suivante
         columnIndex++;
      }while(columnIndex < grid.length);

      //Passer à la ligne suivante
      rowIndex++;
   }while(rowIndex < grid.length);
   
}

/*--OBSERVATEUR DE CELLULE--*/

void clearCell(Grid& grid, Cell& cell){
   cell.content = grid.empty_cell_symbol;
}

bool detectColumnAlignment(const Grid& grid, int column, char symbol, unsigned short int occurences){
   //Initialiser les variables
   bool alignment = false;
   unsigned short int row = 0;
   unsigned short int count = 0;

   //Parcourir la grille
   while(true){

      //Vérifier si on a tout parcouru
      if(row > grid.length){
         break;
      }

      //vérifier si on a trouvé un alignement
      if(count >= occurences){
         alignment=true;
         break;
      }

      //Vérifier si l'élément courant est égal au symbole
      if(getCellContent(grid.grid[row][column]) == symbol){
         count++;
      }else{
         count = 0;
      }

      //Passer à la ligne suivante
      row++;
   }
   return alignment;
}
bool detectRowAlignment(const Grid& grid, int row, char symbol, unsigned short int occurences){
      //Initialiser les variables
   bool alignment = false;
   unsigned short int column = 0;
   unsigned short int count = 0;

   //Parcourir la grille
   while(true){

      //Vérifier si on a tout parcouru
      if(column > grid.length){
         break;
      }

      //vérifier si on a trouvé un alignement
      if(count >= occurences){
         alignment=true;
         break;
      }

      //Vérifier si l'élément courant est égal au symbole
      if(getCellContent(grid.grid[row][column]) == symbol){
         count++;
      }else{
         count = 0;
      }

      //Passer à la ligne suivante
      column++;
   }
   return alignment;
}

bool detectDescendingAlignment(const Grid& grid, int row, int column, char symbol, unsigned short int occurences)
{
    // Initialiser les variables
    unsigned short int count=0;
    bool isFound = false;

    // Parcourir la grille

    while (true)
    {
        // Vérifier si on a tout parcouru
        if (row >= grid.length  || column >= grid.length){
            break;
        }
        if (getCellContent(grid.grid[row][column]) == symbol){
            count++;

            if (count >= occurences){
               isFound = true;
               break;
            }
        }else{
            count = 0;
        }
         row++;
         column++;
    }

    return isFound;
}
bool detectAscendingAlignment(const Grid& grid, int row, int column, char symbol, unsigned short int occurences){
   // Initialiser les variables
    unsigned short int count=0;
    bool isFound = false;

    // Parcourir la grille

    while (true)
    {
      // Vérifier si on a tout parcouru
      if (row < 0  || column > grid.length){
         break;
      }

      if (getCellContent(grid.grid[row][column]) == symbol){
            count++;

            if (count >= occurences){
               isFound = true;
               break;
            }

      }else{
            count = 0;
      }
      row--;
      column++;
   }
   
   return isFound;
}

/* --------------
   Primitives de comparaison 
   -------------*/

/*--COMPARATEUR DE GRILLE--*/
   
bool isEmpty(const Grid& grid){

   //Initialiser les variables
   unsigned short int rowIndex;
   bool isFound;
   unsigned short int columnIndex;

   //Initialiser la recherche
   rowIndex = 0;
   isFound = false;

   //Parcourir les lignes de la grille
   do{
      //Initialiser le parcours des colonnes
      columnIndex = 0;

      if(isFound == true){
         break;
      }

      //Parcourir les colonnes
      do{
         //Vérifier si l'élément est trouvé
         if(grid.grid[rowIndex][columnIndex].content != grid.empty_cell_symbol){
            isFound = true;
         }
         //Passer à la colonne suivante
         columnIndex++;
      }while(columnIndex < grid.length);

      //Passer à la ligne suivante
      rowIndex++;
   }while(rowIndex < grid.length);

   return isFound;
}
bool isEmptyColumn(const Grid& grid, int column){
    //Initialiser les variables
   unsigned short int rowIndex;
   bool isFound;
   unsigned short int columnIndex;

   //Initialiser la recherche
   rowIndex = 0;
   isFound = false;

   //Parcourir les lignes de la grille
   do{
      //Initialiser le parcours des colonnes
      columnIndex = column;

      if(isFound == true){
         break;
      }

      //Vérifier si l'élément est trouvé
      if(grid.grid[rowIndex][columnIndex].content != grid.empty_cell_symbol){
         isFound = true;
      }

      //Passer à la ligne suivante
      rowIndex++;
   }while(rowIndex < grid.length);

   return isFound;
}
bool isEmptyRow(const Grid& grid, int row){
    //Initialiser les variables
   unsigned short int rowIndex;
   bool isFound;
   unsigned short int columnIndex;

   //Initialiser la recherche
   rowIndex = row;
   isFound = false;


   //Initialiser le parcours des colonnes
   columnIndex = 0;

   //Parcourir les colonnes
   do{
      //Vérifier si l'élément est trouvé
      if(grid.grid[rowIndex][columnIndex].content != grid.empty_cell_symbol){
         isFound = true;
      }
      //Passer à la colonne suivante
      columnIndex++;
   }while(columnIndex < grid.length);

   return isFound;
}


bool isFull(const Grid& grid){
   //Initialiser les variables
   unsigned short int rowIndex;
   bool isFound;
   unsigned short int columnIndex;

   //Initialiser la recherche
   rowIndex = 0;
   isFound = true;

   //Parcourir les lignes de la grille
   do{
      //Initialiser le parcours des colonnes
      columnIndex = 0;

      if(isFound == false){
         break;
      }

      //Parcourir les colonnes
      do{
         //Vérifier si l'élément est trouvé
         if(grid.grid[rowIndex][columnIndex].content == grid.empty_cell_symbol){
            isFound = false;
         }
         //Passer à la colonne suivante
         columnIndex++;
      }while(columnIndex < grid.length);

      //Passer à la ligne suivante
      rowIndex++;
   }while(rowIndex < grid.length);

   return isFound;
}
bool isFullColumn(const Grid& grid, int column){
   if(!isValid(grid, column, column)){
      genererException("L'indice de la colonne est invalide");
   }

   //Initialiser les variables
   unsigned short int rowIndex;
   bool isFound;
   unsigned short int columnIndex;

   //Initialiser la recherche
   rowIndex = 0;
   isFound = false;

   //Parcourir les lignes de la grille
   do{
      //Initialiser le parcours des colonnes
      columnIndex = column;

      if(isFound == true){
         break;
      }

      if(grid.grid[rowIndex][columnIndex].content == grid.empty_cell_symbol){
         isFound = true;
      }
 
      //Passer à la ligne suivante
      rowIndex++;
   }while(rowIndex < grid.length);

   return isFound;
}
bool isFullRow(const Grid& grid, int row){
      if(!isValid(grid, row, row)){
      genererException("L'indice de la ligne est invalide");
   }

   //Initialiser les variables
   unsigned short int rowIndex;
   bool isFound;
   unsigned short int columnIndex;

   //Initialiser la recherche
   rowIndex = row;
   isFound = false;

   //Initialiser le parcours des colonnes
   columnIndex = 0;

   //Parcourir les colonnes
   do{
      //Vérifier si l'élément est trouvé
      if(grid.grid[rowIndex][columnIndex].content == grid.empty_cell_symbol){
         isFound = true;
      }
      //Passer à la colonne suivante
      columnIndex++;
   }while(columnIndex < grid.length);

   return isFound;
}

bool isValid(const Grid& grid, int row, int column){
   if(row > grid.length || column > grid.length || row < 0 || column < 0){
      return false;
   }
   return true;
}

bool isVisible(const Grid& grid){
   //Initialiser les variables
   unsigned short int rowIndex;
   bool estVisible;
   unsigned short int columnIndex;

   //Initialiser la recherche
   rowIndex = 0;
   estVisible = true;

   //Parcourir les lignes de la grille
   do{
      //Initialiser le parcours des colonnes
      columnIndex = 0;

      if(estVisible == true){
         break;
      }

      //Parcourir les colonnes
      do{
         //Vérifier si l'élément est trouvé
         if(grid.grid[rowIndex][columnIndex].hiddenCell == grid.hidden_cell_symbol){
            estVisible = true;
         }
         //Passer à la colonne suivante
         columnIndex++;
      }while(columnIndex < grid.length);

      //Passer à la ligne suivante
      rowIndex++;
   }while(rowIndex < grid.length);
}

/*--COMPARATEUR DE CELLULE--*/

bool isVisible(const Cell& cell){
   return cell.hiddenCell;
}

bool isEmpty(const Grid& grid, const Cell& cell){
   return cell.content == grid.empty_cell_symbol;
}

/* --------------
   Entrés / Sorties 
   ------------------*/

void displayGrid(const Grid& grid){
   //Parcourir les lignes

   //Afficher la barre des positions
   cout << "     ";
   for(unsigned short int position=0 ; position < grid.length ; position++){
      cout << position <<"    ";
   }
   cout << endl;

   for (unsigned short int rowIndex=0 ; rowIndex < grid.length ; rowIndex++){

      cout << rowIndex << "    ";
      for (unsigned short int columnIndex=0 ; columnIndex < grid.length ; columnIndex ++){

         cout << grid.grid[rowIndex][columnIndex].content << "    ";

      }
      cout << endl;  
   }
}

/* --------------
   Gestion des erreurs
   ------------------*/
   
void genererException(const string& detailException){
   throw std::invalid_argument(detailException);
}
