#ifndef RLE_H
#define RLE_H

#define BUFFER 16

typedef struct RleBlokk {
    char karakter;          // Az ismétlődő karakter
    int darabszam;          // Hányszor ismétlődik egymás után
} RleBlokk;

typedef struct TomoritettAdat {
    int blokkok_szama;      // A dinamikus tömb aktuális mérete
    unsigned int checksum;  // Az adatintegritást védő ellenőrző összeg
    RleBlokk* blokkok;      // Dinamikusan foglalt tömb a blokkoknak
} TomoritettAdat;

char* file(char* fn);
TomoritettAdat* tomorit(const char* nyers_szoveg);
int checksum(TomoritettAdat* adat);
char* archive_nev_keszit(const char* fajlnev);
void mentes(TomoritettAdat* adat, int checksum, char* archive_nev);
TomoritettAdat* betoltes(char* fn);
char* kitomorit(const TomoritettAdat* adat);

#endif
