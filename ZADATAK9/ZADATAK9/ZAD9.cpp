#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct cvor* pozicija;

typedef struct cvor {
	int br;
	pozicija lijevi;
		pozicija desni;
} cvor;

pozicija dodaj(pozicija root, int broj) {
	if (root == NULL) {
		pozicija novi = (pozicija)malloc(sizeof(cvor));

		if (novi == NULL) {
			printf("greska pri alokaciji");
			return NULL;
		}

		novi->br = broj;
		novi->lijevi = NULL;
		novi->desni = NULL;

		return novi;
	}
	if (broj >= root->br)
		root->lijevi = dodaj(root->lijevi, broj);
	else
		root->desni = dodaj(root->desni, broj);

	return root;

}

void inorder(pozicija root, FILE* dat) {

	if (root == NULL) {
		return;
	}

	inorder(root->lijevi, dat);

	printf("%d", root->br);
	fprintf(dat, "%d", root->br);

	inorder(root->desni, dat);

}


int replace(pozicija root) {

	if (root == NULL)
		return 0;

	int stari = root->br;
	int livasuma = replace(root->lijevi);
	int desnasuma = replace(root->desni);

	root->br = livasuma + desnasuma;

	return stari + livasuma + desnasuma;

}

void free(pozicija root) {

	if (root == NULL)
		return;

	free(root->lijevi);
	free(root->desni);

	free(root);
}

int main(){
	pozicija root = NULL;
	int i, broj;

	srand((unsigned)time(NULL));

	// unos slucajnih brojeva i stvaranje stabla
	for (i = 0; i < 9; i++) {

		broj = rand() % 81 + 10;

		root = dodaj(root, broj);
	}

	// otvaranje datoteke
	FILE* dat = fopen("brojevi.txt", "w");

	if (dat == NULL) {
		printf("greska pri otvaranju datoteke!\n");
		free(root);
		return 1;
	}

	printf("inorder prije zamjene:\n");

	// ispis i spremanje inorder prolaska
	inorder(root, dat);

	printf("\n");

	fclose(dat);

	// zamjena vrijednosti u cvorovima
	replace(root);

	printf("inorder nakon zamjene:\n");

	dat = fopen("brojevi.txt", "w");

	if (dat == NULL) {
		printf("greska pri otvaranju datoteke!\n");
		free(root);
		return 1;
	}

	inorder(root, dat);

	printf("\n");

	fclose(dat);

	// oslobadanje memorije
	free(root);

	return 0;

}



