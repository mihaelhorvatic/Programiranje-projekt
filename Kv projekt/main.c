#define _CRT_SECURE_NO_WARNINGS

#include "namirnice.h"

#include <stdlib.h>

static void prikaziMenu() {

    printf("\n===== EVIDENCIJA ROSITLJA =====\n");

    printf("1. Dodaj namirnicu\n");
    printf("2. Ucitaj namirnice\n");
    printf("3. Ispisi namirnice\n");
    printf("4. Uredi namirnicu\n");
    printf("5. Sortiraj po cijeni\n");
    printf("6. Pretrazi po ID\n");
    printf("7. Obrisi namirnicu\n");
    printf("8. Izlaz\n");
}

int main() {

    int izbor = 0;

    int broj = 0;

    NAMIRNICA* polje = NULL;

    FILE* fp = fopen(FILE_NAME, "rb");

    if (!fp) {

        fp = fopen(FILE_NAME, "wb");

        if (!fp) {

            perror("Greska datoteke");
            return EXIT_FAILURE;
        }

        int n = 0;

        fwrite(&n, sizeof(int), 1, fp);
    }

    fclose(fp);

    do {

        prikaziMenu();

        printf("Odabir: ");
        scanf("%d", &izbor);

        switch ((Izbornik)izbor) {

        case DODAJ:

            dodajNamirnicu(FILE_NAME);

            break;

        case UCITAJ:

            oslobodiMemoriju(&polje);

            polje = ucitajNamirnice(FILE_NAME, &broj);

            if (polje)
                printf("Ucitano %d namirnica!\n", broj);

            break;

        case ISPISI:

            ispisiNamirnice(polje, broj);

            break;

        case UREDI:

            urediNamirnicu(FILE_NAME);

            break;

        case SORTIRAJ:

            sortirajNamirnice(polje, broj);

            break;

        case PRETRAZI:

            pretraziNamirnicu(polje, broj);

            break;

        case OBRISI:

            obrisiNamirnicu(FILE_NAME);

            break;

        case IZLAZ:

            oslobodiMemoriju(&polje);

            printf("Program zavrsen!\n");

            return 0;

        default:

            printf("Nevazeci unos!\n");
        }

    } while (1);

    return 0;
}