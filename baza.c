#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<errno.h>

typedef struct {
char naziv[32];
double vrijednost;
} record;

int main(){


    char znak;
    char ime[17];
    size_t t, l, p, z, g;
    unsigned long j;
    int s;
    record r = {0};

    time_t rawtime;
    struct tm * timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(ime, 17,"log_%Y%m%d.txt", timeinfo);


    /* Postojecu bazu otvaramo bez brisanja; stvaramo je samo ako ne postoji. */
    FILE *f = fopen("d.bin", "r+b");
    if(!f && errno == ENOENT) f = fopen("d.bin", "w+b");
    if(!f){
        printf("ne mogu otvoriti d.bin!\n");
        return 1;
    }
    /* "a": log se nadopunjuje, povijest istog dana ostaje sacuvana. */
    FILE *log = fopen(ime, "a");
    if(!log){
        printf("ne mogu otvoriti log!\n");
        fclose(f);
        return 1;
    }

    while(scanf(" %c", &znak) == 1){


    if(znak == 'a'){
       z = scanf(" %31[^,], %lf", r.naziv, &r.vrijednost);
       if(z != 2){
           printf("greska u inputu!\n");
           exit(1);
        }
       s = fseek(f, 0 , SEEK_END);
       if(s != 0){
           printf("fseek greska!\n");
           exit(1);
       }
       t = fwrite (&r , sizeof(r), 1, f); if(t != 1) exit(1);
       fprintf (log,"a %s, %lf\n", r.naziv, r.vrijednost);
       fflush(log);
    }
    if(znak == 'r'){
        if(scanf("%lu", &j) != 1){
            printf("greska u inputu!\n");
            exit(1);
        }
        s = fseek(f, j*sizeof(r) , SEEK_SET);
        if(s != 0){
            printf("fseek greska!\n");
            continue;
        }
        l = fread(&r, sizeof(r), 1, f);
        if(l != 1){
            printf("fread greska!\n");
            //exit(1);
        }
        else if (l == 1)
            printf("na mjestu %lu nalazi se: %s %lf\n", j, r.naziv, r.vrijednost);
        fprintf (log,"%c %lu\n", znak, j);
        fflush(log);
    }
    if(znak == 'w'){
        if(scanf("%lu", &j) != 1){
            printf("greska u inputu!\n");
            exit(1);
        }
        g = scanf(" %31[^,], %lf", r.naziv, &r.vrijednost);
        if(g != 2){
            printf("greska u inputu!\n");
            exit(1);
        }
        s = fseek(f, j*sizeof(r), SEEK_SET);
        if(s != 0){
            printf("fseek greska!\n");
            continue;   /* bez pisanja na krivo mjesto */
        }
        p = fwrite(&r , sizeof(r), 1, f); if(p != 1) exit(1);
        fprintf (log,"%c %lu %s, %lf \n", znak, j, r.naziv, r.vrijednost);
        fflush(log);
    }
    }
    fclose(f);
    fclose(log);


    return 0;
}
