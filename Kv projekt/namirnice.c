#define _CRT_SECURE_NO_WARNINGS

#include "namirnice.h"

#include <stdlib.h>
#include <string.h>
#include <errno.h>

int ukupnoNamirnica = 0;

static int compareByPrice(const void* a, const void* b) {

    const NAMIRNICA* x = (const NAMIRNICA*)a;
    const NAMIRNICA* y = (const NAMIRNICA*)b;

    if (x->cijena > y->cijena)
        return 1;

    if (x->cijena < y->cijena)
        return -1;

    return 0;
}

static int compareById(const void* a, const void* b) {

    const NAMIRNICA* x = (const NAMIRNICA*)a;
    const NAMIRNICA* y = (const NAMIRNICA*)b;

    return x->id - y->id;
}

void dodajNamirnicu(const char* filename) {

    if (filename == NULL)
        return;

    FILE* fp = fopen(filename, "rb+");

    if (!fp) {

        fp = fopen(filename, "wb+");

        if (!fp) {
            perror("Greska kod stvaranja datoteke");
            return;
        }

        int n = 0;
        fwrite(&n, sizeof(int), 1, fp);
    }

    int broj = 0;

    rewind(fp);

    fread(&broj, sizeof(int), 1, fp);

    NAMIRNICA nova;

    nova.id = broj + 1;

    printf("Naziv: ");
    scanf(" %[^\n]", nova.naziv);

    printf("Cijena: ");
    scanf("%f", &nova.cijena);

    printf("Kolicina: ");
    scanf("%d", &nova.kolicina);

    fseek(fp, 0, SEEK_END);

    fwrite(&nova, sizeof(NAMIRNICA), 1, fp);

    broj++;

    rewind(fp);

    fwrite(&broj, sizeof(int), 1, fp);

    fclose(fp);

    printf("Namirnica dodana!\n");
}

NAMIRNICA* ucitajNamirnice(const char* filename, int* broj) {

    if (filename == NULL || broj == NULL)
        return NULL;

    FILE* fp = fopen(filename, "rb");

    if (!fp) {

        perror("Greska kod otvaranja datoteke");
        return NULL;
    }

    fread(broj, sizeof(int), 1, fp);

    if (*broj <= 0) {

        fclose(fp);
        return NULL;
    }

    NAMIRNICA* polje = (NAMIRNICA*)calloc(*broj, sizeof(NAMIRNICA));

    if (!polje) {

        perror("Greska kod alokacije");
        fclose(fp);
        return NULL;
    }

    fread(polje, sizeof(NAMIRNICA), *broj, fp);

    fclose(fp);

    ukupnoNamirnica = *broj;

    return polje;
}

void ispisiNamirnice(const NAMIRNICA* polje, int broj) {

    if (polje == NULL)
        return;

    for (int i = 0; i < broj; i++) {

        printf("\n-------------------\n");
        printf("ID: %d\n", polje[i].id);
        printf("Naziv: %s\n", polje[i].naziv);
        printf("Cijena: %.2f EUR\n", polje[i].cijena);
        printf("Kolicina: %d\n", polje[i].kolicina);

        printf("Ukupna vrijednost: %.2f EUR\n",
            izracunajVrijednost(polje[i].cijena,
                polje[i].kolicina));
    }
}

void urediNamirnicu(const char* filename) {

    FILE* fp = fopen(filename, "rb+");

    if (!fp) {

        perror("Datoteka ne postoji");
        return;
    }

    int broj = 0;

    fread(&broj, sizeof(int), 1, fp);

    int id;

    printf("ID za uredivanje: ");
    scanf("%d", &id);

    NAMIRNICA temp;

    for (int i = 0; i < broj; i++) {

        fread(&temp, sizeof(NAMIRNICA), 1, fp);

        if (temp.id == id) {

            printf("Novi naziv: ");
            scanf(" %[^\n]", temp.naziv);

            printf("Nova cijena: ");
            scanf("%f", &temp.cijena);

            printf("Nova kolicina: ");
            scanf("%d", &temp.kolicina);

            fseek(fp, -(long)sizeof(NAMIRNICA), SEEK_CUR);

            fwrite(&temp, sizeof(NAMIRNICA), 1, fp);

            fclose(fp);

            printf("Namirnica uredena!\n");

            return;
        }
    }

    fclose(fp);

    printf("Namirnica nije pronadena!\n");
}

void sortirajNamirnice(NAMIRNICA* polje, int broj) {

    if (!polje)
        return;

    qsort(polje, broj, sizeof(NAMIRNICA), compareByPrice);

    printf("Sortirano po cijeni!\n");
}

void pretraziNamirnicu(NAMIRNICA* polje, int broj) {

    if (!polje)
        return;

    int trazeniId;

    printf("Unesite ID: ");
    scanf("%d", &trazeniId);

    qsort(polje, broj, sizeof(NAMIRNICA), compareById);

    NAMIRNICA key;
    key.id = trazeniId;

    NAMIRNICA* rezultat = (NAMIRNICA*)bsearch(
        &key,
        polje,
        broj,
        sizeof(NAMIRNICA),
        compareById
    );

    if (rezultat) {

        printf("\nPronadena namirnica:\n");
        printf("Naziv: %s\n", rezultat->naziv);
        printf("Cijena: %.2f\n", rezultat->cijena);
    }
    else {

        printf("Namirnica nije pronadena!\n");
    }
}

void obrisiNamirnicu(const char* filename) {

    FILE* fp = fopen(filename, "rb");

    if (!fp) {

        perror("Datoteka ne postoji");
        return;
    }

    int broj = 0;

    fread(&broj, sizeof(int), 1, fp);

    NAMIRNICA* polje =
        (NAMIRNICA*)malloc(broj * sizeof(NAMIRNICA));

    if (!polje) {

        fclose(fp);
        return;
    }

    fread(polje, sizeof(NAMIRNICA), broj, fp);

    fclose(fp);

    int id;

    printf("ID za brisanje: ");
    scanf("%d", &id);

    FILE* temp = fopen("temp.bin", "wb");

    if (!temp) {

        perror("Greska temp datoteke");
        free(polje);
        return;
    }

    int noviBroj = 0;

    fwrite(&noviBroj, sizeof(int), 1, temp);

    for (int i = 0; i < broj; i++) {

        if (polje[i].id != id) {

            fwrite(&polje[i],
                sizeof(NAMIRNICA),
                1,
                temp);

            noviBroj++;
        }
    }

    rewind(temp);

    fwrite(&noviBroj, sizeof(int), 1, temp);

    fclose(temp);

    remove(filename);

    rename("temp.bin", filename);

    free(polje);
    polje = NULL;

    printf("Namirnica obrisana!\n");
}

void oslobodiMemoriju(NAMIRNICA** polje) {

    if (*polje != NULL) {

        free(*polje);

        *polje = NULL;
    }
}
