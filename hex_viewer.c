#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

/* Podatak se ne moze procitati (npr. kraj datoteke): javi i zavrsi. */
static int greska_citanja(FILE *f){
    printf("\nfread greska!\n");
    fclose(f);
    return 1;
}

/*
 * Hex-viewer: cita N podataka tipa T iz binarne datoteke D,
 * pocevsi na bajtu P (broji se od nule), i ispisuje ih.
 * Parametri (tim redom):  D  P  N  T
 * Tip T je jedan od: "c" (char), "d" (int), "ld" (long),
 *                    "f" (float), "lf" (double).
 */
int main(int argc, char **argv){

    /* Ocekujemo tocno 4 argumenta: D P N T */
    if(argc != 5){
        printf("uporaba: %s datoteka pozicija broj tip\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if(!f){
        printf("ne mogu otvoriti datoteku!\n");
        return 1;
    }

    /* Pozicija i broj podataka su cijeli brojevi (long), ne double. */
    long pozicija      = atol(argv[2]);
    long broj_podataka = atol(argv[3]);
    long i;

    /* Varijable za citanje pojedinog podatka - velicina tipa
       mora TOCNO odgovarati onome sto je u datoteci. */
    char   temp_c;
    int    temp_d;
    long   temp_ld;
    float  temp_f;
    double temp_lf;   /* "lf" je double (8 bajta), NE long double (16)! */

    if(fseek(f, pozicija, SEEK_SET) != 0){
        printf("fseek greska!\n");
        fclose(f);
        return 1;
    }

    if(argv[4][0] == 'c'){
        /* char: ispisujemo bez razmaka; vidljive znakove kao %c,
           nevidljive kao [%02x] (uz cast u unsigned char da se
           bajt > 127 ne prikaze kao npr. [ffffffe0]). */
        for(i = 0; i < broj_podataka; i++){
            if(fread(&temp_c, sizeof(temp_c), 1, f) != 1) return greska_citanja(f);
            if(isprint((unsigned char)temp_c)) printf("%c", temp_c);
            else printf("[%02x]", (unsigned char)temp_c);
        }
        printf("\n");
    }
    else if(argv[4][0] == 'd'){
        for(i = 0; i < broj_podataka; i++){
            if(fread(&temp_d, sizeof(temp_d), 1, f) != 1) return greska_citanja(f);
            if(i > 0) printf(" ");            /* razmak izmedu podataka */
            printf("%d", temp_d);
        }
        printf("\n");
    }
    else if(argv[4][0] == 'l' && argv[4][1] == 'd'){
        for(i = 0; i < broj_podataka; i++){
            if(fread(&temp_ld, sizeof(temp_ld), 1, f) != 1) return greska_citanja(f);
            if(i > 0) printf(" ");
            printf("%ld", temp_ld);
        }
        printf("\n");
    }
    else if(argv[4][0] == 'f'){
        for(i = 0; i < broj_podataka; i++){
            if(fread(&temp_f, sizeof(temp_f), 1, f) != 1) return greska_citanja(f);
            if(i > 0) printf(" ");
            printf("%f", temp_f);
        }
        printf("\n");
    }
    else if(argv[4][0] == 'l' && argv[4][1] == 'f'){
        for(i = 0; i < broj_podataka; i++){
            if(fread(&temp_lf, sizeof(temp_lf), 1, f) != 1) return greska_citanja(f);
            if(i > 0) printf(" ");
            printf("%lf", temp_lf);          /* double -> %lf (malo l) */
        }
        printf("\n");
    }
    else{
        printf("nepoznat tip: %s (dozvoljeno: c, d, ld, f, lf)\n", argv[4]);
        fclose(f);
        return 1;
    }

    fclose(f);
    return 0;
}
