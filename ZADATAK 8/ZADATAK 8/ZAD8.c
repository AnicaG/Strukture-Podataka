#include <stdio.h>
#include <string.h>
#include <stdlib.h>


typedef struct cvor* position;

typedef struct cvor {

	int br;
	position left;
	position right;
	
}cvor;
#include "levelsort.h"
position new(position, int);
	void inorder(position);
	void preorder(position);
	void postorder(position);



//dodavanje novog clana
position new(position root, int br){
   if (root == NULL) {
	   position new = malloc(sizeof(cvor));

	   new->br = br;
	   new->left = NULL;
	   new->right = NULL;

	   return new;
}

if (br < root->br) 
	root->left = new(root->left, br);

else if (br > root->br) 
	root->right = new(root->right, br);

return root;
}

//Ispis elemenata stabla
//A)inorder
void inorder(position root) {
	if (root != NULL) {
		inorder(root->left);
		printf("%d ", root->br);
		inorder(root->right);
	}
}

//B)preorder
void preorder(position root) {
	if (root != NULL) {
		printf("%d ", root->br);
		preorder(root->left);
		preorder(root->right);
	}
}

//C)Postorder(ljevo desno korijen)
void postorder(position root)
{
	if (root != NULL)
	{
		postorder(root->left);
		postorder(root->right);
		printf("%d ", root->br);
	}
}

//D)levelorder

position trazi(position root, int br) {
	if (root == NULL || root->br == br)
		return root;
			
	if (br < root->br) {
		return trazi(root->left, br);
	}
	return trazi(root->right, br);
}

position trazimin(position root) {
	while (root -> left != NULL)
		root = root->left;

	return root;
}

//brisanje svega
position obrisi(position root, int br) {
	if (root == NULL)
		return NULL;

	if (br < root->br)
		root->left = obrisi(root->left, br);

	else if (br > root->br)
		root->right = obrisi(root->right, br);

	else
	{
		if (root->left == NULL)
		{
			position temp = root->right;
			free(root);
			return temp;
		}

		else if (root->right == NULL)
		{
			position temp = root->left;
			free(root);
			return temp;
		}

		position temp = trazimin(root->right);
		root->br = temp->br;
		root->right = obrisi(root->right, temp->br);
	}

	return root;
}

// oslobadanje memorije cijelog stabla
void oslobodi(position root) {
	if (root != NULL) {
		oslobodi(root->left);
		oslobodi(root->right);
		free(root);
	}
}

int main()
{
	position root = NULL;
	position pronaden = NULL;

	// unos elemenata
	root = new(root, 4);
	root = new(root, 2);
	root = new(root, 7);
	root = new(root, 6);
	root = new(root, 5);

	// ispis na razlicite nacine
	printf("\ninorder: ");
	inorder(root);

	printf("\npreorder: ");
	preorder(root);

	printf("\npostorder: ");
	postorder(root);

	printf("\nlevelorder: ");
	levelorder(root);

	// trazenje elementa koji postoji
	pronaden = trazi(root, 6);

	if (pronaden != NULL)
		printf("\nelement 6 je pronaden");
	else
		printf("\nelement 6 nije pronaden");

	// trazenje elementa koji nepostoji
	pronaden = trazi(root, 10);

	if (pronaden != NULL)
		printf("\nelement 10 je pronaden");
	else
		printf("\nelement 10 nije pronaden");

	// brisanje lista
	root = obrisi(root, 2);

	printf("\nnakon brisanja 2: ");
	inorder(root);

	// brisanje cvora s jednim djetetom
	root = obrisi(root, 6);

	printf("\nnakon brisanja 6: ");
	inorder(root);

	// brisanje cvora s dva djeteta
	root = obrisi(root, 4);

	printf("\nnakon brisanja 4: ");
	inorder(root);

	// oslobadanje memorije
	oslobodi(root);

	return 0;
}
