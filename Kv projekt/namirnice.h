#ifndef NAMIRNICE_H
#define NAMIRNICE_H

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

#define MAX_NAZIV 50
#define FILE_NAME "namirnice.bin"

#define CLEAR_BUFFER() while(getchar() != '\n')

typedef enum {
    DODAJ = 1,
    UCITAJ,
    ISPISI,
    UREDI,
    SORTIRAJ,
    PRETRAZI,
    OBRISI,
    IZLAZ
} Izbornik;

typedef struct {
    int id;
    char naziv[MAX_NAZIV];
    float cijena;
    int kolicina;
} NAMIRNICA;

extern int ukupnoNamirnica;

inline float izracunajVrijednost(float cijena, int kolicina) {
    return cijena * kolicina;
}

void dodajNamirnicu(const char* filename);
NAMIRNICA* ucitajNamirnice(const char* filename, int* broj);
void ispisiNamirnice(const NAMIRNICA* polje, int broj);
void urediNamirnicu(const char* filename);
void obrisiNamirnicu(const char* filename);
void sortirajNamirnice(NAMIRNICA* polje, int broj);
void pretraziNamirnicu(NAMIRNICA* polje, int broj);
void oslobodiMemoriju(NAMIRNICA** polje);

#endif

