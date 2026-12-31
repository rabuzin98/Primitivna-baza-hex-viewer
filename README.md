# Binarne datoteke u C-u: primitivna baza + hex-viewer

Dva povezana programa u jeziku C koja demonstriraju rad s **binarnim
datotekama**: prvi zapisuje strukture u binarnu bazu, drugi ih čita i ispisuje
u čitljivom obliku. Zajedno pokrivaju cijeli ciklus — od zapisa sirovih bajtova
do njihove interpretacije.

Projekt je nastao kao zadaća iz kolegija *Računarstvo i praktikum* (PMF) i
pokazuje izravno pozicioniranje pomoću `fseek()`, čitanje/pisanje struktura
fiksne veličine te osnovnu ideju arhitekture baze podataka: glavna datoteka za
stanje uz transakcijski log za povijest operacija.

---

## Sadržaj

- [`baza.c` — primitivna baza podataka](#bazac--primitivna-baza-podataka)
- [`hex_viewer.c` — hex-viewer](#hex_viewerc--hex-viewer)
- [Kako se dva programa nadopunjuju](#kako-se-dva-programa-nadopunjuju)
- [Tehnički detalji](#tehnički-detalji)

---

## `baza.c` — primitivna baza podataka

Program pohranjuje zapise fiksne veličine u binarnu datoteku `d.bin`, uz
istovremeno bilježenje svih operacija u tekstualni log.

Podaci se pohranjuju kao struktura:

```c
typedef struct {
    char naziv[32];
    double vrijednost;
} record;
```

Zbog fiksne veličine (`sizeof(record)` = **40 bajta**: 32 za `naziv` + 8 za
`double`), zapis broj `j` uvijek počinje na bajtu `j * sizeof(record)`. To
omogućuje **izravan pristup** bilo kojem zapisu jednim skokom (`fseek`), umjesto
sekvencijalnog čitanja.

Program čita naredbe sa standardnog ulaza dok ne naiđe na kraj ulaza (EOF,
`Ctrl-D`):

| Naredba | Format unosa            | Značenje                          |
|:-------:|-------------------------|-----------------------------------|
| `a`     | `a naziv, vrijednost`   | Dodaje zapis na **kraj** datoteke |
| `r`     | `r j`                   | Čita zapis na poziciji `j`        |
| `w`     | `w j naziv, vrijednost` | Prepisuje zapis na poziciji `j`   |

Svaki unos se, uz izvršavanje, zapisuje i u **log datoteku** naziva
`log_YYYYMMDD.txt` (datum se generira preko `strftime()`). Ideja loga je da se
oštećena glavna datoteka može rekonstruirati ponovnim izvođenjem zabilježenih
transakcija.

### Kompajliranje i pokretanje

```bash
gcc baza.c -o baza
./baza
```

### Primjer

Ulaz (prazna baza, bez postojeće datoteke `d.bin`):

```
a A, 42
a B, 43
a C, 44
r 0
r 2
w 0 A, 45
r 0
```

Ispis:

```
na mjestu 0 nalazi se: A 42.000000
na mjestu 2 nalazi se: C 44.000000
na mjestu 0 nalazi se: A 45.000000
```

### Obrada grešaka

- **Neispravan unos** (naziv duži od 31 znaka) — ispisuje se `greska u inputu!`.
- **Nevaljana pozicija za pisanje** (`w -1`) — ispisuje se `fseek greska!`.
- **Čitanje nepostojećeg zapisa** (`r 100`) — ispisuje se `fread greska!`.
- Provjeravaju se povratne vrijednosti `fwrite()`, `fread()` i `fseek()`.

---

## `hex_viewer.c` — hex-viewer

Program čita `N` podataka zadanog tipa iz binarne datoteke, počevši na zadanom
bajtu, i ispisuje ih u čitljivom obliku. Time se rješava nedostatak binarnih
datoteka — to što se ne mogu izravno čitati tekstualnim editorom.

Parametri se zadaju redom: **datoteka**, **pozicija** (bajt, broji se od nule),
**broj podataka**, **tip**.

| Oznaka tipa | C tip    |
|:-----------:|----------|
| `c`         | `char`   |
| `d`         | `int`    |
| `ld`        | `long`   |
| `f`         | `float`  |
| `lf`        | `double` |

Za tip `char`, vidljivi znakovi ispisuju se normalno (`%c`), a nevidljivi kao
heksadekadski kôd u uglatim zagradama (`[%02x]`). Za ostale tipove, kad je broj
podataka veći od jedan, podaci se razdvajaju razmakom.

### Kompajliranje i pokretanje

```bash
gcc hex_viewer.c -o viewer
./viewer d.bin 0 6 c
```

### Primjeri

Uz `d.bin` napravljen dodavanjem `Aaaaa, 42` i `Bbbbb, 43`:

```
./viewer d.bin 0 6 c       ->  Aaaaa[00]
./viewer d.bin 40 6 c      ->  Bbbbb[00]
./viewer d.bin 32 1 lf     ->  42.000000
./viewer d.bin 32 2 d      ->  0 1078263808
./viewer d.bin 32 2 f      ->  0.000000 3.078125
./viewer d.bin 32 8 c      ->  [00][00][00][00][00][00]E@
```

---

## Kako se dva programa nadopunjuju

`baza.c` zapisuje strukture u `d.bin` u sirovom binarnom obliku. `hex_viewer.c` čita te iste
bajtove i interpretira ih prema zadanom tipu. Zajedno pokazuju obje strane rada s
binarnim podacima: kako se zapisuju i kako se čitaju.

Primjer istog polja gledanog na dva načina — vrijednost `42.0` (tipa `double`)
zapisana na bajtu 32:

```
./viewer d.bin 32 1 lf     ->  42.000000          (ispravno kao double)
./viewer d.bin 32 2 d      ->  0 1078263808        (istih 8 bajta kao dva int-a)
```

Isti bajtovi, različita interpretacija — upravo to je bit binarnog zapisa.

---

## Tehnički detalji

- **Binarni vs tekstualni zapis.** Glavna datoteka (`d.bin`) je binarna radi
  brzine i uštede prostora — struktura se u datoteku kopira točno onako kako je u
  memoriji. Log je tekstualni jer služi za ljudski čitljiv pregled i
  rekonstrukciju.
- **Veličina tipa mora odgovarati.** Pri čitanju binarnih podataka veličina C
  tipa mora točno odgovarati onome što je zapisano. Npr. `double` je 8 bajta, a
  `long double` 16 — čitanje krivim tipom daje besmislen rezultat.
- **Zaštita od predugog unosa.** Format `%31[^,]` čita najviše 31 znak naziva
  (plus null-terminator staje u polje od 32), čime se sprječava prelijevanje
  spremnika.
- **Prenosivost.** Binarni zapis brojeva ovisi o arhitekturi (little/big endian,
  IEEE-754), pa binarne datoteke nisu nužno prenosive između različitih sustava —
  poznato ograničenje ovakvog pristupa.

---

## Struktura repozitorija

```
.
├── baza.c         # primitivna baza podataka
├── hex_viewer.c         # hex-viewer
└── README.md
```
