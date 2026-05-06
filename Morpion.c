#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#define WINDOW_WIDTH 406
#define WINDOW_HEIGHT 405
// Structure contenant tous les �l�ments de la SDL
typedef struct TSDL
{
    SDL_Texture *ecran;				// Repr�sente la fen�tre d'affichage
    SDL_Texture *fond;
    SDL_Texture *croix;
    SDL_Texture *boule;

    SDL_Renderer *rendu;
} TSDL ;

// Structure contenant tous les �l�ments du jeu
typedef struct TJeu
{
    int		Plateau[3][3];			// Le plateau du jeu
    int		TourJeu;				// 0 -> boule , 1 -> croix
    int		Coups;					// Stocke le nombre de coups jou�s
} TJeu;

//----------------------------------------------------------------------
// Fonction de chargement d'une image
//----------------------------------------------------------------------
SDL_Texture *ChargerImage(char nomFichier[256], TSDL *SDL)
{
    SDL_Surface *img;
    SDL_Texture *tmp;

    img=SDL_LoadBMP(nomFichier);
    if(img==NULL)
    {
        printf("Erreur chargement image %s : %s",nomFichier,SDL_GetError());
        exit(0);
    }
    // Cr�er une texture avec le contenu de l'image
    tmp = SDL_CreateTextureFromSurface(SDL->rendu, img);
    // Lib�rer l'espace m�moire qui correspopnd � l'image
    SDL_FreeSurface(img);
    return tmp;
}
//----------------------------------------------------------------------
// Fonction d'initialisation de la SDL et de chargement des images
//----------------------------------------------------------------------
void InitSDL(TSDL *SDL)
{
    int i;
    char nomFichier[256];

    // Initialisation de la SDL
    SDL_Window *window;
    SDL_Renderer *renderer;

    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow("Jeu de Morpion",
                              SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                              WINDOW_WIDTH, WINDOW_HEIGHT,
                              0);
    SDL->rendu  = SDL_CreateRenderer(window, -1, 0);
    // Chargement des image + application de la couleur de transparence pour certaines
    SDL->croix = ChargerImage("images/croix.bmp", SDL);
    SDL->boule = ChargerImage("images/boule.bmp", SDL);
    SDL->fond = ChargerImage("images/fond.bmp", SDL);

}
//----------------------------------------------------------------------
// Affiche le plateau du jeu
// Cette fonction affiche l'�tat du jeu
//----------------------------------------------------------------------
void Affichage(TSDL *SDL, TJeu *Jeu)
{
    int			i,j;
    SDL_Rect	src={0,0,0,0}, dest={0,0,100,100};

    // Affiche le fond
    dest.x=0;
    dest.y=0;
     // R�cup�rer la largeur et la hauteur de la texture dans src
    SDL_QueryTexture(SDL->fond, NULL, NULL,&src.w, &src.h);
    // Copier toute la texture qui aux coordonn�es donn�es par dst
    SDL_RenderCopy(SDL->rendu, SDL->fond, &src, &dest);
    // Affiche les "pions" des joueurs sur le plateau
    for(i=0; i<3; i++)
    {
        for(j=0; j<3; j++)
        {
            dest.x = 55+110*j;
            dest.y = 55+110*i;
             dest.h = dest.w = 82 ;
            switch(Jeu->Plateau[i][j])
            {
            case 0:

                SDL_QueryTexture(SDL->boule, NULL, NULL,&src.w, &src.h);
                //SDL_Ma
                //SDL_SetColorKey(SDL->boule,SDL_SRCCOLORKEY,255);
                SDL_RenderCopy(SDL->rendu, SDL->boule, &src, &dest);
                break;
            case 1:
                SDL_QueryTexture(SDL->croix, NULL, NULL,&src.w, &src.h);
                SDL_RenderCopy(SDL->rendu, SDL->croix, &src, &dest);
                break;
            }
        }
    }
    // Rafraichir l'�cran
    SDL_RenderPresent(SDL->rendu);// Afficher le rendu sur l'�cran
    SDL_Delay(20);
}
//----------------------------------------------------------------------
// Initialise le plateau du jeu
//----------------------------------------------------------------------
void InitJeu(TJeu *Jeu){
	int i,j;

	// -1 code case vide
	for(i=0;i<3;i++){
		for(j=0;j<3;j++){
			Jeu->Plateau[i][j] = -1;
		}
	}
	Jeu->TourJeu = 0;
	Jeu->Coups = 0;
}
//----------------------------------------------------------------------
// Traite les clics
// Cette fonction r�agit en fonction des clics
// Elle est ind�pendante de l'affichage
// Elle retourne le code "du vainqueur" -2 partie nulle, -1 : pas finie, 0 : boule, 1 : croix
//----------------------------------------------------------------------
int TraiterClic(TJeu *Jeu,int clicX,int clicY){
	int i;


	// Si la case est d�j� occup�e, on ne fait rien, et on sort direct
	if(Jeu->Plateau[clicY][clicX]!=-1) return -1;

	// Inscrit le coup jou�
	Jeu->Plateau[clicY][clicX] = Jeu->TourJeu;
	Jeu->TourJeu = 1-Jeu->TourJeu;					// Changement de tour de jeu
	Jeu->Coups++;									// Un coup de plus


	// Boucles de d�tection de victoire (alignement horizontaux et verticaux SEULEMENT)
	for(i=0;i<3;i++){
		if(Jeu->Plateau[i][0] == Jeu->Plateau[i][1] && Jeu->Plateau[i][0] == Jeu->Plateau[i][2] && Jeu->Plateau[i][0] != -1){
			return Jeu->Plateau[i][0];
		}
		if(Jeu->Plateau[0][i] == Jeu->Plateau[1][i] && Jeu->Plateau[0][i] == Jeu->Plateau[2][i] && Jeu->Plateau[0][i] != -1){
			return Jeu->Plateau[0][i];
		}
	}

	// Victoire sur les diagonales
	if(Jeu->Plateau[0][0] == Jeu->Plateau[1][1] && Jeu->Plateau[0][0] == Jeu->Plateau[2][2] && Jeu->Plateau[0][0] != -1){
			return Jeu->Plateau[0][0];
	}
	if(Jeu->Plateau[0][2] == Jeu->Plateau[1][1] && Jeu->Plateau[0][2] == Jeu->Plateau[2][0] && Jeu->Plateau[0][2] != -1){
			return Jeu->Plateau[0][2];
	}

	// D�tection de partie nulle
	if(Jeu->Coups == 9) return -2;

	// Sinon personne n'a gagn�, on joue encore
	return -1;
}
//----------------------------------------------------------------------
// Boucle d'�v�nements du jeu
//----------------------------------------------------------------------
void LancerJeu(TSDL *SDL,TJeu *Jeu){
	SDL_Event	ev;
	int			finJeu;
	SDL_Rect	dest;

	finJeu = -1;
	Affichage(SDL,Jeu);
	while(finJeu == -1){									// Tant que le jeu n'est pas fini
		while(SDL_PollEvent(&ev)){
			switch(ev.type){
				case SDL_QUIT:
					exit(0);
					break;
				case SDL_MOUSEBUTTONDOWN:					// Pour un �v�nement souris clic gauche
					if(ev.button.button == SDL_BUTTON_LEFT){
						if(ev.button.x>=36 && ev.button.x<= 366 && ev.button.y>=36 && ev.button.y<=366){
							// On traite le clic en ayant d�termin� sur quelle case du jeu on a cliqu�
							finJeu = TraiterClic(Jeu,(ev.button.x-55)/111,(ev.button.y-55)/111);
						}
					}
					// On affiche le jeu pour "r�pondre au clic"
					Affichage(SDL,Jeu);
					break;
			}
		}
		// Affichage du jeu "pour faire vivre le chronom�tre"
		Affichage(SDL,Jeu);
	}

	// Quand on est ici c'est que le jeu est termin�, finJeu contient le code du vainqueur
	// On proc�de � l'affichage de la fin de la partie
	dest.x=25;
	dest.y=156;
	switch(finJeu){
	    exit(0);

	}
	// On rafraichi l'�cran
	//SDL_UpdateRect(SDL->ecran,0,0,0,0);
}


int main(int argc, char *argv[])
{
    TSDL SDL;
	TJeu Jeu;

	InitSDL(&SDL);				// On initialise la SDL
	InitJeu(&Jeu);				// On initialise le jeu
	LancerJeu(&SDL,&Jeu);		// On lance le jeu
	SDL_Delay(3000);			// Quand le jeu est fini, 3 secondes et c'est parti

    return 0;
}
