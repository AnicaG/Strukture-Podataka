#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struktura artikla
typedef struct Artikl* PozicijaA;

typedef struct Artikl {
    char naziv[50];
    int kolicina;
    double cijena;
    PozicijaA Next;
} Artikl;

// Struktura racuna
typedef struct Racun* PozicijaR;

typedef struct Racun {
    char datum[11];
    PozicijaA artikli;
    PozicijaR Next;
} Racun;


// Funkcija za umetanje artikla u sortiranu listu
PozicijaA dodajArtikl(PozicijaA prvi, char* naziv, int kolicina, double cijena)
{
    PozicijaA novi = NULL;
    PozicijaA trenutni = NULL;

    novi = (PozicijaA)malloc(sizeof(Artikl));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return prvi;
    }

    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    novi->Next = NULL;

    // Ako je lista prazna ili novi artikl ide na pocetak
    if (prvi == NULL || strcmp(naziv, prvi->naziv) < 0) {
        novi->Next = prvi;
        return novi;
    }

    trenutni = prvi;

    // Trazenje mjesta za umetanje
    while (trenutni->Next != NULL &&
        strcmp(trenutni->Next->naziv, naziv) <= 0) {
        trenutni = trenutni->Next;
    }

    novi->Next = trenutni->Next;
    trenutni->Next = novi;

    return prvi;
}


// Funkcija za ucitavanje jednog racuna iz datoteke
PozicijaR ucitajRacun(char* imeDatoteke)
{
    FILE* fp = NULL;
    PozicijaR novi = NULL;
    char red[200];
    char naziv[50];
    int kolicina;
    double cijena;

    fp = fopen(imeDatoteke, "r");

    if (fp == NULL) {
        printf("Ne mogu otvoriti datoteku %s!\n", imeDatoteke);
        return NULL;
    }

    novi = (PozicijaR)malloc(sizeof(Racun));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        fclose(fp);
        return NULL;
    }

    novi->artikli = NULL;
    novi->Next = NULL;

    // Prvi red datoteke predstavlja datum
    if (fgets(novi->datum, sizeof(novi->datum), fp) == NULL) {
        free(novi);
        fclose(fp);
        return NULL;
    }

    // Uklanjanje znaka novog reda
    novi->datum[strcspn(novi->datum, "\r\n")] = '\0';

    // Citanje artikala iz datoteke
    while (fgets(red, sizeof(red), fp) != NULL) {

        if (sscanf(red, " %49[^,], %d, %lf",
            naziv, &kolicina, &cijena) == 3) {

            // Uklanjanje razmaka na kraju naziva
            naziv[strcspn(naziv, "\r\n")] = '\0';

            int duzina = strlen(naziv);

            while (duzina > 0 && naziv[duzina - 1] == ' ') {
                naziv[duzina - 1] = '\0';
                duzina--;
            }

            // Umetanje artikla u sortiranu listu
            novi->artikli = dodajArtikl(
                novi->artikli, naziv, kolicina, cijena
            );
        }
    }

    fclose(fp);

    return novi;
}


// Funkcija za umetanje racuna u sortiranu listu po datumu
PozicijaR dodajRacun(PozicijaR prvi, PozicijaR novi)
{
    PozicijaR trenutni = NULL;

    if (novi == NULL)
        return prvi;

    // Umetanje na pocetak
    if (prvi == NULL || strcmp(novi->datum, prvi->datum) < 0) {
        novi->Next = prvi;
        return novi;
    }

    trenutni = prvi;

    // Trazenje odgovarajuceg mjesta
    while (trenutni->Next != NULL &&
        strcmp(trenutni->Next->datum, novi->datum) <= 0) {
        trenutni = trenutni->Next;
    }

    novi->Next = trenutni->Next;
    trenutni->Next = novi;

    return prvi;
}


// Funkcija za ucitavanje svih racuna iz racuni.txt
PozicijaR ucitajSveRacune(const char* imeDatoteke)
{
    FILE* fp = NULL;
    PozicijaR prvi = NULL;
    PozicijaR novi = NULL;
    char ime[256];

    fp = fopen(imeDatoteke, "r");

    if (fp == NULL) {
        printf("Ne mogu otvoriti %s!\n", imeDatoteke);
        return NULL;
    }

    // Citanje imena datoteka koje sadrze racune
    while (fgets(ime, sizeof(ime), fp) != NULL) {

        ime[strcspn(ime, "\r\n")] = '\0';

        if (strlen(ime) == 0)
            continue;

        // Ucitavanje pojedinog racuna
        novi = ucitajRacun(ime);

        // Umetanje racuna po datumu
        if (novi != NULL)
            prvi = dodajRacun(prvi, novi);
    }

    fclose(fp);

    return prvi;
}


// Funkcija za ispis svih racuna i njihovih artikala
void ispisiRacune(PozicijaR prvi)
{
    PozicijaA artikl = NULL;

    while (prvi != NULL) {

        printf("\nDatum racuna: %s\n", prvi->datum);
        printf("Artikli:\n");

        artikl = prvi->artikli;

        while (artikl != NULL) {
            printf("%s | Kolicina: %d | Cijena: %.2lf\n",
                artikl->naziv,
                artikl->kolicina,
                artikl->cijena);

            artikl = artikl->Next;
        }

        prvi = prvi->Next;
    }
}


// Funkcija za racunanje ukupne potrosnje i kolicine artikla
void pretraziArtikl(PozicijaR prvi, char* naziv,
    char* datumOd, char* datumDo)
{
    PozicijaA artikl = NULL;
    int ukupnaKolicina = 0;
    double ukupnaCijena = 0;

    // Prolazak kroz sve racune
    while (prvi != NULL) {

        // Provjera pripada li datum zadanom razdoblju
        if (strcmp(prvi->datum, datumOd) >= 0 &&
            strcmp(prvi->datum, datumDo) <= 0) {

            artikl = prvi->artikli;

            // Pretrazivanje artikala na racunu
            while (artikl != NULL) {

                if (strcmp(artikl->naziv, naziv) == 0) {

                    ukupnaKolicina += artikl->kolicina;

                    // Kolicina * cijena jednog artikla
                    ukupnaCijena += artikl->kolicina * artikl->cijena;
                }

                artikl = artikl->Next;
            }
        }

        prvi = prvi->Next;
    }

    // Ispis rezultata
    printf("\nRezultati pretrage:\n");
    printf("Artikl: %s\n", naziv);
    printf("Ukupna kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno: %.2lf EUR\n", ukupnaCijena);
}


// Funkcija za oslobadanje liste artikala
PozicijaA oslobodiArtikle(PozicijaA prvi)
{
    PozicijaA temp = NULL;

    while (prvi != NULL) {
        temp = prvi;
        prvi = prvi->Next;
        free(temp);
    }

    return NULL;
}


// Funkcija za oslobadanje liste racuna i svih artikala
PozicijaR oslobodiRacune(PozicijaR prvi)
{
    PozicijaR temp = NULL;

    while (prvi != NULL) {

        temp = prvi;
        prvi = prvi->Next;

        // Prvo oslobadamo artikle unutar racuna
        temp->artikli = oslobodiArtikle(temp->artikli);

        // Zatim oslobadamo sam racun
        free(temp);
    }

    return NULL;
}


// GLAVNI PROGRAM
int main()
{
    PozicijaR racuni = NULL;

    char naziv[50];
    char datumOd[11];
    char datumDo[11];

    // Ucitavanje svih racuna iz datoteka
    racuni = ucitajSveRacune("racuni.txt");

    if (racuni == NULL) {
        printf("Nema ucitanih racuna!\n");
        return 0;
    }

    // Ispis svih ucitanih racuna
    ispisiRacune(racuni);

    // Unos podataka za pretrazivanje
    printf("\nUnesite naziv artikla: ");
    scanf(" %49[^\n]", naziv);

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf("%10s", datumOd);

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf("%10s", datumDo);

    // Izracun potrosnje i kolicine
    if (strcmp(datumOd, datumDo) <= 0) {
        pretraziArtikl(racuni, naziv, datumOd, datumDo);
    }
    else {
        printf("Neispravan vremenski raspon!\n");
    }

    // Oslobadanje sve zauzete memorije
    racuni = oslobodiRacune(racuni);

    return 0;
}
