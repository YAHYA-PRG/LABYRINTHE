#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
typedef struct cellule{
	int x ;
	int y ;
	bool visite ;
	int nord_cellule ;
	int est_cellule ;
	int ouest_cellule ;
	int sud_cellule ;
}cellule;
void initialisation_de_labyrnithe (int lig, int col, cellule** LAB){
	int i , j ;
	for (j = 0; j < lig ; j++){
		for (i = 0; i < col ; i++){
			LAB[j][i].y = i ;
			LAB[j][i].x = j ;
			LAB[j][i].visite = false ; /*la cellule pas encore visitée */
			LAB[j][i].nord_cellule = 1;
            LAB[j][i].est_cellule = 1;
            LAB[j][i].ouest_cellule = 1;
            LAB[j][i].sud_cellule = 1;
		}
	}
}
cellule** generer_labyrnithe(int lig, int col, int x, int y, cellule** LAB ){
     int directionInitial ;
     int k ;
     int direction ;
     int xi , yj ;

	LAB[y][x].visite = true ;
	directionInitial = rand()% 4;
	for ( k = 0; k < 4 ; k++ ){
		direction = (directionInitial + k) % 4;
		if ( direction == 0 ){
			xi = x ;
			yj = y - 1 ;
		}
			else if ( direction == 1) {
				xi = x ;
				yj = y + 1 ;
			}
				else if ( direction == 2 ){
					xi = x - 1 ;
					yj = y ;
				}

					else {
						xi = x + 1;
						yj = y ;
					}

	if ( (yj < lig && 0 <= yj) && ( xi < col && 0 <= xi) ){
		if ( LAB[yj][xi].visite == false ){
            if ( direction == 0 ){
				LAB[y][x].nord_cellule = 0;
				LAB[yj][xi].sud_cellule = 0;
			}

			else if ( direction == 1) {
                LAB[y][x].sud_cellule = 0;
				LAB[yj][xi].nord_cellule = 0;
			}
				else if ( direction == 2 ){
                    LAB[y][x].ouest_cellule = 0;
                    LAB[yj][xi].est_cellule = 0;
				}


					else {
                        LAB[y][x].est_cellule = 0;
                   		LAB[yj][xi].ouest_cellule = 0;
					}
					generer_labyrnithe(lig, col, xi, yj, LAB);
				}
			}
		}

return LAB;
}
void afficher_labyrnithe (int lig ,int col, cellule** LAB){
	int i, j;
	for(j = 0; j < lig; j++){
		for(i = 0; i < col; i++){
			if(LAB[j][i].nord_cellule == 1){
				printf("----");
				}else{
			    	printf("    ");
			}
		}
			printf("\n");
       for(i = 0; i < col; i++){
            if(LAB[j][i].ouest_cellule == 1){
                printf("|");
                }else{
                    printf(" ");
				}
				printf("   ");
			}
  			 if(LAB[j][col-1].est_cellule == 1){
				printf("|");
			    }else{
                	printf(" ");
					}
				printf("\n");
			}

       	for(i = 0; i < col; i++){
			if(LAB[lig-1][i].sud_cellule == 1){
                printf("----");
                }else{
                    printf("    ");
				}
			}
			printf("\n");
}

char* resoudre_labyrinthe(int lig, int col, cellule** LAB,int xPE, int yPE, int xPS, int yPS, char* chemin, int pas) {
    int directionInitial;
    int k;
    int direction;
    int xi, yj;
    int mur_ouvert;
    char lettre;

    if (xPE == xPS && yPE == yPS) {
        chemin[pas] = '\0';
        return chemin;
    }

    LAB[yPE][xPE].visite = true;
    directionInitial = rand() % 4;

    for (k = 0; k < 4; k++) {
        direction = (directionInitial + k) % 4;
        if (direction == 0) {
            xi = xPE;
            yj = yPE - 1;
            mur_ouvert = (LAB[yPE][xPE].nord_cellule == 0);
            lettre = 'N';
        }
        else if (direction == 1) {
            xi = xPE;
            yj = yPE + 1;
            mur_ouvert = (LAB[yPE][xPE].sud_cellule == 0);
            lettre = 'S';
        }
        else if (direction == 2) {
            xi = xPE - 1;
            yj = yPE;
            mur_ouvert = (LAB[yPE][xPE].ouest_cellule == 0);
            lettre = 'O';
        }
        else {
            xi = xPE + 1;
            yj = yPE;
            mur_ouvert = (LAB[yPE][xPE].est_cellule == 0);
            lettre = 'E';
        }

        if ((yj < lig && 0 <= yj) && (xi < col && 0 <= xi)) {
            if (LAB[yj][xi].visite == false && mur_ouvert) {
                chemin[pas] = lettre;
                if (resoudre_labyrinthe(lig, col, LAB, xi, yj, xPS, yPS,chemin, pas + 1) != NULL) {
                    return chemin;
                }
            }
        }
    }

    return NULL;
}
void modifier_labyrinthe(int lig, int col, int y, int x, int k, cellule** LAB ){
	int direction;
	for(k = 0; k < 3; ) {
	y = rand() % lig;
	x = rand() % col;
	direction = rand() % 4;
	if (direction == 0 && 0 < y && LAB[y][x].nord_cellule == 1){
		LAB[y][x].nord_cellule == 0;
		LAB[y-1][x].sud_cellule == 0;
		k++;
		}
   		 else if (direction == 1 && y < lig - 1 && LAB[y][x].sud_cellule == 1) {
            LAB[y][x].sud_cellule = 0;
            LAB[y + 1][x].nord_cellule = 0;
            k++;
        }
        else if (direction == 2 && x > 0 && LAB[y][x].ouest_cellule == 1) {
            LAB[y][x].ouest_cellule = 0;
            LAB[y][x - 1].est_cellule = 0;
            k++;
        }
        else if (direction == 3 && x < col - 1 && LAB[y][x].est_cellule == 1) {
            LAB[y][x].est_cellule = 0;
            LAB[y][x + 1].ouest_cellule = 0;
            k++;
        }
    }
}
char** tous_solutions_possibles(int lig,int col,cellule** LAB ,int x , int y , int xPS , int yPS ,
 char chemin[], int pas, char** solutions , int* nbrSolutions){
		int yj,xi, k , directionInitial ;
		int direction ;
		LAB[y][x].visite = true ;
		if ( y==yPS && x==xPS ){
			chemin [pas]='\0';
			if (*nbrSolutions <10 ){
				strcpy(solutions[*nbrSolutions],chemin);
				(*nbrSolutions)++;
			}
			LAB[y][x].visite = false;
			return solutions;
		}
			directionInitial = rand()% 4;
	for ( k = 0; k < 4 ; k++ ){
		direction = (directionInitial + k) % 4;
		if ( direction == 0 ){
			xi = x ;
			yj = y - 1 ;
		}
			else if ( direction == 1) {
				xi = x ;
				yj = y + 1 ;
			}
				else if ( direction == 2 ){
					xi = x - 1 ;
					yj = y ;
				}

					else {
						xi = x + 1;
						yj = y ;
					}

	if ( (yj < lig && 0 <= yj) && ( xi < col && 0 <= xi) ){
            if ( direction == 0 ){
				if ( LAB[y][x].nord_cellule==0&&LAB[yj][xi].visite == false ){
						chemin[pas]='N';
						tous_solutions_possibles(lig,col,LAB ,xi , yj , xPS , yPS ,
  						chemin, pas+1, solutions , nbrSolutions);
				}
			}

			else if ( direction == 1) {
                if ( LAB[y][x].sud_cellule==0&&LAB[yj][xi].visite == false ){
						chemin[pas]='S';
						tous_solutions_possibles(lig,col,LAB ,xi , yj , xPS , yPS ,
  						chemin, pas+1, solutions , nbrSolutions);
				}
			}
				else if ( direction == 2 ){
                    if ( LAB[y][x].ouest_cellule==0&&LAB[yj][xi].visite == false ){
						chemin[pas]='O';
						tous_solutions_possibles(lig,col,LAB ,xi , yj , xPS , yPS ,
  						chemin, pas+1, solutions , nbrSolutions);
				}
				}


					else {
                        if ( LAB[y][x].est_cellule==0&&LAB[yj][xi].visite == false ){
						chemin[pas]='E';
						tous_solutions_possibles(lig,col,LAB ,xi , yj , xPS , yPS ,
  						chemin, pas+1, solutions , nbrSolutions);
				}
					}
				
				}
			}
			LAB[y][x].visite=false;
	return solutions ;
		}

char** solutions_optimale(char** solutions , int nbrSolutions , char** optimale , int * nbroptimale ) {
	int i , pas , pasMIN ;
	pasMIN=strlen(solutions[0]);
	for (i=1;i<nbrSolutions;i++){
		pas=strlen(solutions[i]);
		if(pas<pasMIN){
			pasMIN=pas;
			}
		}
		for (i=0;i<nbrSolutions;i++){
           if (strlen(solutions[i])==pasMIN){
            strcpy(optimale[*nbroptimale],solutions[i]);
            (*nbroptimale)++;
           }
        }
        return optimale ;
}
void solutions_condenser(char** optimale, int nbroptimale){
    int i , j , pas , compteur ;
    char* chemin;
    for (j=0 ; j<nbroptimale;j++){
        chemin=optimale[j];
        pas=strlen(chemin);
        compteur=1;
        for(i=0 ;i<pas-1;i++ ){
            if (chemin[i]==chemin[i+1]){
                compteur++;
            }
            else{
                printf("%d%c ",compteur,chemin[i]);
                compteur=1;
            }
        }
        printf("%d%c ",compteur,chemin[pas-1]);
        printf("\n");
    }
}

int main () {
		int i, j, col, lig, x, y;
		cellule** LAB;
		int yPE, xPE, yPS, xPS;
		char* pas;
		char* chemin;
		char* solution;
		char** solutions ;
		char** resultat ;
		int nbrSolutions=0;
		char** optimale ;
		int nbroptimale=0;
		printf("taper les elements du labyrnithe:\n");
		scanf("%d%d",&lig ,&col);
		 LAB = malloc(lig * sizeof(cellule*));
		for (j = 0; j < lig; j++ ){
			LAB[j] = malloc(col * sizeof(cellule));
}
initialisation_de_labyrnithe(lig, col, LAB);
 y = rand()% lig ;
 x = rand()% col ;
generer_labyrnithe(lig, col, x, y, LAB);
afficher_labyrnithe(lig, col, LAB);
for (j = 0; j < lig; j++) {
    for (i = 0; i < col; i++) {
        LAB[j][i].visite = false;
    }
}
xPE = rand() % col;
yPE = rand() % lig;
do {
    xPS = rand() % col;
    yPS = rand() % lig;
} while (xPE == xPS && yPE == yPS);

chemin = malloc((lig * col + 1) * sizeof(char));
solution = resoudre_labyrinthe(lig, col, LAB, xPE, yPE, xPS, yPS, chemin, 0);
if (solution[0] == '\0'){
	printf("aucun deplacement ");
}else if(solution!=NULL){
	printf("PE(%d, %d) --> PS(%d, %d)\n", xPE, yPE, xPS, yPS);
	printf("Chemin : %s\n", solution);
}

modifier_labyrinthe(lig, col, 0, 0, 0, LAB);
afficher_labyrnithe(lig, col, LAB);
for (y = 0; y < lig; y++) {
        for (x = 0; x < col; x++) {
            LAB[y][x].visite = false;
        }
    }
if (resoudre_labyrinthe(lig, col, LAB, xPE, yPE, xPS, yPS, chemin, 0) != NULL) {
     printf("Chemin modifie: %s\n", chemin);
    }
    
for (y = 0; y < lig; y++) {
        for (x = 0; x < col; x++) {
            LAB[y][x].visite = false;
        }
    }
solutions=malloc(10*sizeof(char*));
for (j=0 ; j<10 ; j++ ){
	solutions[j]=malloc((lig*col+1)*sizeof(char));
}
resultat=tous_solutions_possibles(lig,col,LAB ,xPE , yPE , xPS , yPS ,
  						chemin, 0, solutions , &nbrSolutions);
printf("apres modification : \n");
printf("\n Nombre de solutions : %d\n ", nbrSolutions );
for (j=0 ; j<nbrSolutions ; j++ ) {
	printf("solution : %s\n ",resultat[j]);
}
optimale=malloc(10*sizeof(char*));
for(j=0;j<10 ; j++ ){
	optimale[j]=malloc((lig*col)*sizeof(char));
}
resultat=solutions_optimale(solutions,nbrSolutions,optimale,&nbroptimale );
printf("\n nombre de solutions optimale: %d \n" , nbroptimale );
for (j=0 ; j<nbroptimale ; j++ ) {
	printf("solution : %s \n",resultat[j]);
}
printf("solution condenser est :\n ");
solutions_condenser(optimale,nbroptimale);


    for(j=0 ; j < lig ; j++){
        free(LAB[j]);
    }
    free(LAB);

     
    free(chemin);
    
        for(j = 0; j < 10; j++)
            free(solutions[j]);

        free(solutions);
        
        for(j = 0; j < 10; j++)
            free(optimale[j]);

        free(optimale);
        
        
	getchar(); // Vide le '\n' restant du scanf
    getchar(); // Met la console Dev-C++ en pause jusqu'à l'appui sur Entrée


    return 0;
}
