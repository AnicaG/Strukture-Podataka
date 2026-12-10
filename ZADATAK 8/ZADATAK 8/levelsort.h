
#pragma once

typedef struct red* positionr;

typedef struct red {
    position stablo;
    positionr next;
} red;

// dodavanje novog elementa na kraj reda
void dodajured(position root, positionr* front, positionr* rear)
{
    positionr novi = malloc(sizeof(red));

    if (novi == NULL)
        return;

    novi->stablo = root;
    novi->next = NULL;

    // ako je red prazan, novi element je i pocetak i kraj
    if (*rear == NULL)
        *front = novi;
    else
        (*rear)->next = novi;

    *rear = novi;
}

// uzimanje prvog elementa iz reda
position uzmiizreda(positionr* front, positionr* rear)
{
    positionr temp = *front;
    position root = temp->stablo;

    // pomicanje pocetka reda na sljedeci element
    *front = temp->next;

    // ako je red prazan, i kraj postaje NULL
    if (*front == NULL)
        *rear = NULL;

    free(temp);

    return root;
}

// ispis stabla po razinama
void levelorder(position root)
{
    positionr front = NULL;
    positionr rear = NULL;
    position temp;

    if (root == NULL)
        return;

    // dodajemo korijen stabla u red
    dodajured(root, &front, &rear);

    // ponavljamo dok red nije prazan
    while (front != NULL)
    {
        // uzimamo prvi element iz reda
        temp = uzmiizreda(&front, &rear);

        printf("%d ", temp->br);

        // dodajemo lijevo dijete ako postoji
        if (temp->left != NULL)
            dodajured(temp->left, &front, &rear);

        // dodajemo desno dijete ako postoji
        if (temp->right != NULL)
            dodajured(temp->right, &front, &rear);
    }
}
