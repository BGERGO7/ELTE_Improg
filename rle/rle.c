#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rle.h"

char* file(const char* fn){
    FILE* fin = fopen(fn, "r");
    if(fin == NULL){
        fprintf(stderr, "Az allomany nem letezik: %s\n", fn);
        return NULL;
    }

    size_t capacity = BUFFER;
    size_t length = 0;
    char* buffer = malloc(capacity);
    if(buffer == NULL){
        fprintf(stderr, "Nem sikerult memoriat foglalni.\n");
        fclose(fin);
        return NULL;
    }

    int ch;
    while((ch = fgetc(fin)) != EOF){
        if(length == capacity){
            size_t new_capacity = capacity * 2;
            char* new_buffer = realloc(buffer, new_capacity);
            if(new_buffer == NULL){
                fprintf(stderr, "Nem sikerult boviteni a puffert.\n");
                free(buffer);
                fclose(fin);
                return NULL;
            }

            buffer = new_buffer;
            capacity = new_capacity;
        }

        buffer[length] = (char)ch;
        length++;
    }

    fclose(fin);

    if(length == 0){
        fprintf(stderr, "A fajl ures: %s\n", fn);
        free(buffer);
        return NULL;
    }
    char* exact_buffer = realloc(buffer, length + 1);
    if(exact_buffer == NULL){
        fprintf(stderr, "Nem sikerult a puffer meretet beallitani.\n");
        free(buffer);
        return NULL;
    }

    exact_buffer[length] = '\0';
    return exact_buffer;
}

TomoritettAdat* tomorit(const char* nyers_szoveg){
    if(nyers_szoveg == NULL){
        fprintf(stderr, "A tomoritendo szoveg nem lehet NULL.\n");
        return NULL;
    }

    TomoritettAdat* tomoritett = malloc(sizeof *tomoritett);
    if(tomoritett == NULL){
        fprintf(stderr, "Nem sikerult memoriat foglalni a tomoritett adatoknak.\n");
        return NULL;
    }

    tomoritett->blokkok_szama = 0;
    tomoritett->checksum = 0;
    tomoritett->blokkok = NULL;

    const char* p = nyers_szoveg;
    while(*p != '\0'){
        char karakter = *p;
        int darabszam = 0;

        while(*p == karakter){
            darabszam++;
            p++;
        }

        int uj_blokkok_szama = tomoritett->blokkok_szama + 1;
        
        RleBlokk* uj_blokkok = realloc(tomoritett->blokkok,uj_blokkok_szama * sizeof *tomoritett->blokkok);
        if(uj_blokkok == NULL){
            fprintf(stderr, "Nem sikerult boviteni a blokktombot.\n");
            free(tomoritett->blokkok);
            free(tomoritett);
            return NULL;
        }

        tomoritett->blokkok = uj_blokkok;
        RleBlokk* uj_blokk = tomoritett->blokkok + tomoritett->blokkok_szama;
        uj_blokk->karakter = karakter;
        uj_blokk->darabszam = darabszam;
        tomoritett->blokkok_szama++;
    }

    return tomoritett;
}

unsigned int checksum(TomoritettAdat* adat){

    if(adat == NULL){
        fprintf(stderr, "Nem lehet elerni az adatot!\n");
        return -1;
    }

    unsigned long long cs = 0;

    if(adat->blokkok_szama == 0){
        return (unsigned int)cs;
    }

    if(adat->blokkok == NULL){
        fprintf(stderr, "Nem lehet elerni a blokkokat!\n");
        return -1;
    }

    RleBlokk* p = adat->blokkok;
    RleBlokk* lp = adat->blokkok + adat->blokkok_szama;

    

    while (p != lp)
    {
        cs = cs * 31;
        cs = cs + (unsigned int)p->karakter + (unsigned int)p->darabszam;
        cs = cs % 1000000007;

        p++;
    }

    return (unsigned int)cs;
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

void mentes(TomoritettAdat* adat, unsigned int checksum, char* archive_nev){
    FILE* fout = fopen(archive_nev, "w");

    if(fout == NULL){
        fprintf(stderr, "Fajl letrehozasa sikertelen!\n");
        return;
    }

    fprintf(fout, "HEADER: %d;CS:%u\n", adat->blokkok_szama, checksum);

    RleBlokk* blokk = adat->blokkok;
    for (int i = 0; i < adat->blokkok_szama; i++)
    {
        unsigned int ascii = (unsigned char)blokk->karakter;
        fprintf(fout, "%u;%d\n", ascii, blokk->darabszam);
        blokk++;
    }
    
    fclose(fout);
}

TomoritettAdat* betoltes(char* fajlnev){
    FILE* fin;

    fin = fopen(fajlnev, "r");
    if(fin == NULL){
        fprintf(stderr, "Nem sikerult a fajlt betolteni\n");
        return NULL;
    }

    int blokkok_szama;
    unsigned int mentett_checksum;

    if(fscanf(fin, "HEADER: %d;CS:%u",&blokkok_szama, &mentett_checksum) != 2){
        fprintf(stderr, "Hibas vagy hianyzo fejlec.\n");
        fclose(fin);
        return NULL;
    }

    if(blokkok_szama < 0){
        fprintf(stderr, "Hibas blokkszam a fejlecben.\n");
        fclose(fin);
        return NULL;
    }

    TomoritettAdat* adat = malloc(sizeof *adat);
    if(adat == NULL){
        fprintf(stderr, "Nem sikerult memoriat foglalni\n");
        fclose(fin);
        return NULL;
    }
    adat->blokkok_szama = blokkok_szama;
    adat->checksum = 0;
    adat->blokkok = NULL;

    if(blokkok_szama > 0){
        adat->blokkok = malloc(blokkok_szama * sizeof *adat->blokkok);

        if(adat->blokkok == NULL){
            fprintf(stderr, "Nem sikerult memoriat foglalni a blokkoknak\n");
            free(adat);
            fclose(fin);
            return NULL;
        }
    }

    RleBlokk* p = adat->blokkok;
    for (int i = 0; i < blokkok_szama; i++)
    {
        unsigned int ascii;
        int darab;

        if(fscanf(fin, "%u;%d",&ascii, &darab) != 2 || ascii > 127 || darab <= 0){
            fprintf(stderr, "KRITIKUS HIBA: az archive checksumja nem egyezik, az adat modosulhatott!\n");
            free(adat->blokkok);
            free(adat);
            fclose(fin);
            return NULL;
        }

        p->karakter = (char)ascii;
        p->darabszam = darab;
        p++;
    }

    char extra;
    if(fscanf(fin, " %c", &extra) == 1){
        fprintf(stderr, "Extra adat az archive fajl vegen.\n");
        free(adat->blokkok);
        free(adat);
        fclose(fin);
        return NULL;
    }

    fclose(fin);

    unsigned int uj_checksum = checksum(adat);
    if(uj_checksum != mentett_checksum){
        fprintf(stderr, "A checksum nem egyezik!\n");
        free(adat->blokkok);
        free(adat);
        return NULL;
    }
    
    adat->checksum = uj_checksum;
    return adat;

}

char* kitomorit(const TomoritettAdat* adat){
    if(adat == NULL){
        fprintf(stderr, "Nem sikerult elerni az adatokat\n");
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
    const RleBlokk* blokk = adat->blokkok;
    const RleBlokk* vege = blokk + adat->blokkok_szama;

    while(blokk != vege){
        if(blokk->darabszam <= 0){
            fprintf(stderr, "Hibas karakterdarabszam.\n");
            return NULL;
        }
        hossz += blokk->darabszam;
        blokk++;
    }

    char* kitomoritett = malloc(hossz + 1);
    if(kitomoritett == NULL){
        fprintf(stderr, "A memoriafoglalas sikertelen\n");
        return NULL;
    }

    char* cel = kitomoritett;
    blokk = adat->blokkok;

    while(blokk != vege){
        for(int i = 0; i < blokk->darabszam; i++){
            *cel = blokk->karakter;
            cel++;
        }
        blokk++;
    }

    *cel = '\0';
    return kitomoritett;
}

static void felszabadit_adat(TomoritettAdat* adat){
    if(adat != NULL){
        free(adat->blokkok);
        free(adat);
    }
}

int main(int argc, char *argv[]){
    if(argc < 2){
        fprintf(stderr, "Kerem adja meg a file nevet!\n");
        return 1;
    }

    char* szoveg = file(argv[1]);
    if(szoveg == NULL){
        fprintf(stderr, "Hiba a fajl beolvasas kozben\n");
        return 1;
    }

    TomoritettAdat* adat = tomorit(szoveg);
    if(adat == NULL){
        fprintf(stderr, "Tomoritesi hiba\n");
        free(szoveg);
        return 1;
    }

    unsigned int kiszamitott_checksum = checksum(adat);
    char* archive_nev = archive_nev_keszit(argv[1]);
    if(archive_nev == NULL){
        fprintf(stderr, "Nem sikerult memoriat foglalni a fajlnevhez.\n");
        free(szoveg);
        felszabadit_adat(adat);
        return 1;
    }

    mentes(adat, kiszamitott_checksum, archive_nev);

    TomoritettAdat* betoltott_adat = betoltes(archive_nev);
    if(betoltott_adat == NULL){
        fprintf(stderr, "Betoltesi vagy validacios hiba.\n");
        free(archive_nev);
        free(szoveg);
        felszabadit_adat(adat);
        return 1;
    }

    char* kitomoritett = kitomorit(betoltott_adat);
    if(kitomoritett == NULL){
        fprintf(stderr, "Kitomoritesi hiba.\n");
        free(archive_nev);
        free(szoveg);
        felszabadit_adat(adat);
        felszabadit_adat(betoltott_adat);
        return 1;
    }

    if(strcmp(kitomoritett, szoveg) != 0){
        fprintf(stderr, "A kitomoritett es az eredeti szoveg nem egyezik.\n");
        free(kitomoritett);
        free(archive_nev);
        free(szoveg);
        felszabadit_adat(adat);
        felszabadit_adat(betoltott_adat);
        return 1;
    }
    printf("A kitomoritett es az eredeti szoveg megegyezik.\n");

    size_t eredeti_meret = strlen(szoveg);
    FILE* archive_fajl = fopen(archive_nev, "rb");
    if(archive_fajl == NULL){
        fprintf(stderr, "Nem sikerult lekerdezni a fajlmereteket.\n");
        free(kitomoritett);
        free(archive_nev);
        free(szoveg);
        felszabadit_adat(adat);
        felszabadit_adat(betoltott_adat);
        return 1;
    }

    size_t archive_meret = 0;
    int karakter;
    while((karakter = fgetc(archive_fajl)) != EOF){
        archive_meret++;
    }

    if(eredeti_meret == 0){
        fprintf(stderr, "Az eredeti fajl ures.\n");
        free(kitomoritett);
        free(archive_nev);
        free(szoveg);
        felszabadit_adat(adat);
        felszabadit_adat(betoltott_adat);
        return 1;
    }

    double arany = 100.0 * (double)archive_meret / (double)eredeti_meret;
    printf("A tomoritesi rata: %.2f%%\n", arany);

    free(archive_nev);
    free(kitomoritett);
    free(szoveg);
    felszabadit_adat(adat);
    felszabadit_adat(betoltott_adat);
    return 0;
}
