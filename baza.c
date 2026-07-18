#include<stdio.h>
#include<stdlib.h>
#include<time.h>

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
    record r;

    time_t rawtime;
    struct tm * timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(ime, 17,"log_%Y%m%d.txt", timeinfo);


    FILE *f = fopen("d.bin", "wb");
    if(!f) return 1;
    FILE *log = fopen(ime, "w+");
    if(!log) return 1;

    f = fopen("d.bin", "r+b");

    while(scanf(" %c", &znak) == 1){


    if(znak == 'a'){
       z = scanf(" %31[^,], %lf", r.naziv, &r.vrijednost);
       if(z != 2){
           printf("greska u inputu!\n");
           exit(1);
        }
       fseek(f, 0 , SEEK_END);
       t = fwrite (&r , sizeof(r), 1, f); if(t != 1) exit(1);
       fprintf (log,"a %s, %lf\n", r.naziv, r.vrijednost);
       fflush(log);
    }
    if(znak == 'r'){
        scanf("%lu", &j);
        fseek(f, j*sizeof(r) , SEEK_SET);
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
        scanf("%lu", &j);
        g = scanf(" %31[^,], %lf", r.naziv, &r.vrijednost);
        if(g != 2){
            printf("greska u inputu!\n");
            exit(1);
        }
        s = fseek(f, j*sizeof(r), SEEK_SET);
        if(s != 0) printf("fseek greska!\n");
        p = fwrite(&r , sizeof(r), 1, f); if(p != 1) exit(1);
        fprintf (log,"%c %lu %s, %lf \n", znak, j, r.naziv, r.vrijednost);
        fflush(log);
    }
    }
    fclose(f);
    fclose(log);


    return 0;
}
