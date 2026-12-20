#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "rle.h"

char* file(char* fn){
    FILE* fp = fopen(fn, "r");

    if(fp == NULL){
        printf("Hiba a fajl megnyitasakor!\n");
        return NULL;
    }

    int length = 0;
    int capacity = BUFFER;
    int c;
    char* chs = malloc(capacity);
    if(chs == NULL){
        printf("Hiba a memoriafoglalasnal\n");
        fclose(fp);
        return NULL;    
    }

    while ((c = fgetc(fp)) != EOF){
        if(length == BUFFER){
            int new_capacity = capacity * 2;
            char* new_chs = realloc(chs, new_capacity);
            if(new_chs == NULL){
                printf("Hiba a reallokacional\n");
                free(chs);
                fclose(fp);
                return NULL;
            }
            chs = new_chs;
            capacity = new_capacity;
        }
        chs[length] = (char)c;
        length++;
    }

    fclose(fp);


    if(length == 0){
        printf("A fajl ures\n");
        free(chs);
        return NULL;
    }

    char* exact_chs = realloc(chs, length + 1);
    if(exact_chs == NULL){
        printf("Hiba a memora reallokacioban\n");
        free(chs);
        return NULL;
    }

    exact_chs[length] = '\0';
    return exact_chs;
}

TomoritettAdat* tomorit(const char* nyers_szoveg){
    if(nyers_szoveg == NULL){
        printf("A tomoritendo szoveg nem lehet null\n");
        return NULL;
    }

    TomoritettAdat* adat = malloc(sizeof(*adat));
    if(adat == NULL){
        printf("Hiba a memoriafoglalaskor\n");
        return NULL;
    }

    adat->blokkok_szama = 0;
    adat->checksum = 0;
    adat->blokkok = NULL;


    const char *p = nyers_szoveg;
    while(*p != '\0'){
        
        char karakter = *p;
        int darabszam = 0;

        while(*p == karakter){
            darabszam++;
            p++;
        }

        int uj_blokkok_szama = adat->blokkok_szama + 1;

        RleBlokk* uj_blokkok = realloc(adat->blokkok, uj_blokkok_szama * sizeof *adat->blokkok);
        if(uj_blokkok == NULL){
            printf("Nem sikerult tomoriteni a blokkokat\n");
            free(adat->blokkok);
            free(adat);
            return NULL;
        }

        adat->blokkok = uj_blokkok;
        RleBlokk* uj_blokk = adat->blokkok + adat->blokkok_szama;
        uj_blokk->karakter = karakter;
        uj_blokk->darabszam = darabszam;
        adat->blokkok_szama++;
    }

    return adat;
    
}

int checksum(TomoritettAdat* adat){
    if(adat == NULL){
        printf("Hibas bemeneti parameter a checksumnal\n");
        return -1;
    }
    
    int cs = 0;

    if(adat->blokkok_szama == 0){
        return cs;
    }

    RleBlokk* p = adat->blokkok;
    for (int i = 0; i < adat->blokkok_szama; i++)
    {
        cs = cs * 31;
        cs = cs + (unsigned int)p->karakter + (unsigned int)p->darabszam;
        cs = cs % 1000000007;
        p++;
    }

    return cs;
    
}


char* archive_nev_keszit(const char* fajlnev){
    const char* alapnev = strrchr(fajlnev, '/');
    alapnev = (alapnev == NULL) ? fajlnev : alapnev + 1;

    const char* pont = strrchr(alapnev, '.');
    if(pont == NULL || pont == alapnev){
        pont = fajlnev + strlen(fajlnev);
    }

    size_t nev_hossz = (size_t)(pont - fajlnev);
    char* archive_nev = malloc(nev_hossz + sizeof ".archive");
    if(archive_nev == NULL){
        return NULL;
    }

    memcpy(archive_nev, fajlnev, nev_hossz);
    strcpy(archive_nev + nev_hossz, ".archive");
    return archive_nev;
}

void mentes(TomoritettAdat* adat, int checksum, char* archive_nev){
    if(adat == NULL){
        printf("Hibas tomb parameter\n");
        return;
    }

    FILE* fp = fopen(archive_nev, "w");

    if(fp == NULL){
        printf("A fajl megnyitasa sikertelen\n");
        return;
    }

    fprintf(fp, "HEADER: %d;CS:%d\n", adat->blokkok_szama, checksum);

    RleBlokk* blokk = adat->blokkok;
    for (int i = 0; i < adat->blokkok_szama; i++)
    {
        unsigned int ascii = (unsigned char)blokk->karakter;
        fprintf(fp, "%u;%d\n",ascii, blokk->darabszam);
        blokk++;
    }

    fclose(fp);
    
}

TomoritettAdat* betoltes(char* fn){
    FILE* fp = fopen(fn, "r");

    if(fp == NULL){
        printf("Nem sikerult a fajlt megnyitni.\n");
        return NULL;
    }

    int blokkok_szama;
    int mentett_checksum;

    if(fscanf(fp, "HEADER: %d;CS:%d", &blokkok_szama, &mentett_checksum) != 2){
        printf("Hibas vagy hianyzo fejlec\n");
        fclose(fp);
        return NULL;
    }

    if(blokkok_szama < 0){
        printf("Hibas blokkszam a fejlecben\n");
        fclose(fp);
        return NULL;
    }

    TomoritettAdat* adat = malloc(sizeof(*adat));
    if(adat == NULL){
        printf("Nem sikerult memoriat foglalni!\n");
        fclose(fp);
        return NULL;
    }

    adat->blokkok_szama = blokkok_szama;
    adat->checksum = 0;
    adat->blokkok = NULL;

    if(blokkok_szama > 0){
        adat->blokkok = malloc(blokkok_szama * sizeof(*adat->blokkok));

        if(adat->blokkok == NULL){
            printf("Nem sikerult memoriat foglalni!\n");
            fclose(fp);
            free(adat);
            return NULL;
        }
    }

    RleBlokk *p = adat->blokkok;
    for (int i = 0; i < blokkok_szama; i++)
    {
        unsigned int ascii;
        int darab;

        if(fscanf(fp, "%u;%d", &ascii, &darab) != 2 || ascii > 127 || darab <= 0){
            printf("KIRITIKUS HIBA: file modositas\n");
            free(adat->blokkok);
            free(adat);
            fclose(fp);
            return NULL;
        }

        p->karakter = (char)ascii;
        p->darabszam = darab;
        p++;
    }

    fclose(fp);
    int uj_checksum = checksum(adat);
    if(uj_checksum != mentett_checksum){
        printf("A checksum nem egyezik\n");
        free(adat->blokkok);
        free(adat);
        return NULL;
    }

    adat->checksum = uj_checksum;
    return adat;
    
}

char* kitomorit(const TomoritettAdat* adat){
    if(adat == NULL){
        printf("Hibas adat!\n");
        return NULL;
    }

    if(adat->blokkok_szama < 0){
        fprintf(stderr, "Hibas tomoritett adat.\n");
        return NULL;
    }

    if(adat->blokkok_szama == 0){
        char* ures = malloc(1);
        if(ures == NULL){
            fprintf(stderr, "A memoriafoglalas sikertelen\n");
            return NULL;
        }
        *ures = '\0';
        return ures;
    }

    if(adat->blokkok == NULL){
        fprintf(stderr, "Hibas tomoritett adat.\n");
        return NULL;
    }


    int hossz = 0;
    RleBlokk* p = adat->blokkok;

    for (int i = 0; i < adat->blokkok_szama; i++)
    {
        if(p->darabszam <= 0){
            printf("Hibas karakterdbszam\n");
            return NULL;
        }

        hossz += p->darabszam;
        p++;
    }

    char *kitomoritett = malloc(hossz + 1);
    if (kitomoritett == NULL) {
        fprintf(stderr, "A memoriafoglalas sikertelen\n");
        return NULL;
    }

    char *cel = kitomoritett;
    p = adat->blokkok;

    for (int blokk_index = 0;
         blokk_index < adat->blokkok_szama;
         blokk_index++, p++) {
        for (int i = 0; i < p->darabszam; i++) {
            *cel++ = p->karakter;
        }
    }

    *cel = '\0';
    return kitomoritett;
    
}

