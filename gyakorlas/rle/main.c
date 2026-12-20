#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rle.h"

int main(int argc, char* argv[]){
    if(argc < 2){
        printf("Kerem adja meg a file nevet!\n");
        return 1;
    }

    char* szoveg = file(argv[1]);
    if(szoveg == NULL){
        printf("Hiba a beolvasas kozben!\n");
        return 1;
    }

    TomoritettAdat* adat = tomorit(szoveg);
    if(adat == NULL){
        free(szoveg);
        printf("Tomoritesi hiba\n");
        return 1;
    }

    int kiszamitott_checksum = checksum(adat);
    char* archive_nev = archive_nev_keszit(argv[1]);
    if(archive_nev == NULL){
        printf("Hiba a nev keszites kozben\n");
        free(szoveg);
        free(adat->blokkok);
        free(adat);
        return 1;
    }

    mentes(adat, kiszamitott_checksum, archive_nev);

    TomoritettAdat* betoltott_adat = betoltes(archive_nev);
    if(betoltott_adat == NULL){
        printf("Betoltesi vagy validacios hiba\n");
        free(archive_nev);
        free(szoveg);
        free(adat->blokkok);
        free(adat);
        return 1;
    }

    char* kitomoritett = kitomorit(betoltott_adat);
    if(kitomoritett == NULL){
        printf("Kitomoritesi hiba\n");
        free(archive_nev);
        free(szoveg);
        free(adat->blokkok);
        free(adat);
        free(betoltott_adat->blokkok);
        free(betoltott_adat);
        return 1;
    }

    if(strcmp(kitomoritett, szoveg) != 0){
        printf("A ket szoveg nem egyezik\n");
        free(archive_nev);
        free(szoveg);
        free(adat->blokkok);
        free(adat);
        free(betoltott_adat->blokkok);
        free(betoltott_adat);
        return 1;
    }
    
    printf("A kitomoritett es az eredeti szoveg megegyezik.\n");

    size_t eredeti_meret = strlen(szoveg);
    FILE* archive_fajl = fopen(archive_nev, "rb");
    if(archive_fajl == NULL){
        fprintf(stderr, "Nem sikerult lekerdezni a fajlmereteket.\n");
        free(archive_nev);
        free(szoveg);
        free(adat->blokkok);
        free(adat);
        free(betoltott_adat->blokkok);
        free(betoltott_adat);
        return 1;
    }


    size_t archive_meret = 0;
    int karakter;

    while ((karakter = fgetc(archive_fajl)) != EOF)
    {
        archive_meret++;
    }

    fclose(archive_fajl);

    if(eredeti_meret == 0){
        printf("Az eredeti fajl ures\n");
        free(archive_nev);
        free(szoveg);
        free(adat->blokkok);
        free(adat);
        free(betoltott_adat->blokkok);
        free(betoltott_adat);
        return 1;
    }

    double arany = 100.0 * (double)archive_meret / (double)eredeti_meret;
    printf("A tomoritesi arany: %.2f%%\n", arany);


    free(archive_nev);
    free(szoveg);
    free(adat->blokkok);
    free(adat);
    free(betoltott_adat->blokkok);
    free(betoltott_adat);

    return 0;
} 
