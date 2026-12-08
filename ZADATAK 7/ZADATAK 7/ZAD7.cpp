#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Dir {
    char name[50];
    struct Dir* par;    /* roditeljski direktorij (za cd..) */
    struct Dir* child;  /* pocetak vezane liste pod-direktorija */
    struct Dir* next;   /* sljedeci pod-direktorij na istoj razini */
} Dir;

/* Stvara novi direktorij */
Dir* new_dir(const char* name, Dir* par) {
    Dir* d =(Dir *) malloc(sizeof(Dir));
    strcpy(d->name, name);
    d->par = par;
    d->child = NULL;
    d->next = NULL;
    return d;
}

/* 1 - md: dodaje novi pod-direktorij u vezanu listu djece */
void md(Dir* cur, const char* name) {
    Dir* d = new_dir(name, cur);

    if (cur->child == NULL) {
        cur->child = d;
    }
    else {
        Dir* p = cur->child;
        while (p->next != NULL) {
            p = p->next;
        }
        p->next = d;
    }
    printf("Napravljen '%s'.\n", name);
}

/* 2 - cd dir: ulazi u pod-direktorij ako postoji */
Dir* cd(Dir* cur, const char* name) {
    Dir* p = cur->child;
    while (p != NULL) {
        if (strcmp(p->name, name) == 0) {
            return p;
        }
        p = p->next;
    }
    printf("Nema direktorija '%s'.\n", name);
    return cur;
}

/* 3 - cd..: vraca u prethodni direktorij */
Dir* cd_up(Dir* cur) {
    if (cur->par != NULL) {
        return cur->par;
    }
    printf("Vec si u root-u.\n");
    return cur;
}

/* 4 - dir: ispisuje pod-direktorije trenutnog direktorija */
void list_dir(Dir* cur) {
    Dir* p = cur->child;
    if (p == NULL) {
        printf("(prazno)\n");
        return;
    }
    while (p != NULL) {
        printf("<DIR> %s\n", p->name);
        p = p->next;
    }
}

/* Cisti svu memoriju pri izlazu */
void free_all(Dir* d) {
    if (d == NULL) return;
    free_all(d->child);
    free_all(d->next);
    free(d);
}

int main(void) {
    Dir* root = new_dir("root", NULL);
    Dir* cur = root;
    int op;
    char name[50];

    do {
        printf("\n[%s] 1-md  2-cd  3-cd..  4-dir  5-izlaz: ", cur->name);
        scanf("%d", &op);

        if (op == 1) {
            printf("Ime: ");
            scanf("%49s", name);
            md(cur, name);
        }
        else if (op == 2) {
            printf("Ime: ");
            scanf("%49s", name);
            cur = cd(cur, name);
        }
        else if (op == 3) {
            cur = cd_up(cur);
        }
        else if (op == 4) {
            list_dir(cur);
        }
    } while (op != 5);

    free_all(root);
    return 0;
}