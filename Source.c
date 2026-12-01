#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>


typedef struct Cvor {
    int podatak;
    struct Cvor* sljedeci;
} Cvor;


Cvor* vrh = NULL;


Cvor* pocetak = NULL;
Cvor* kraj = NULL;


// STOG


void pushStog() {
    Cvor* novi = malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->podatak = rand() % 91 + 10;
    novi->sljedeci = vrh;
    vrh = novi;

    printf("Dodano na stog: %d\n", novi->podatak);
}

void popStog() {
    if (vrh == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    Cvor* temp = vrh;

    printf("Uklonjeno sa stoga: %d\n", temp->podatak);

    vrh = vrh->sljedeci;
    free(temp);
}


void ispisStog() {
    Cvor* temp = vrh;

    if (temp == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    printf("Stog: ");

    while (temp != NULL) {
        printf("%d ", temp->podatak);
        temp = temp->sljedeci;
    }

    printf("\n");
}

// RED


void pushRed() {
    Cvor* novi = malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->podatak = rand() % 91 + 10;
    novi->sljedeci = NULL;

    if (pocetak == NULL) {
        pocetak = novi;
        kraj = novi;
    }
    else {
        kraj->sljedeci = novi;
        kraj = novi;
    }

    printf("Dodano u red: %d\n", novi->podatak);
}

void popRed() {
    if (pocetak == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    Cvor* temp = pocetak;

    printf("Uklonjeno iz reda: %d\n", temp->podatak);

    pocetak = pocetak->sljedeci;

    if (pocetak == NULL) {
        kraj = NULL;
    }

    free(temp);
}

void ispisRed() {
    Cvor* temp = pocetak;

    if (temp == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    printf("Red: ");

    while (temp != NULL) {
        printf("%d ", temp->podatak);
        temp = temp->sljedeci;
    }

    printf("\n");
}


void oslobodi() {
    while (vrh != NULL) {
        Cvor* temp = vrh;
        vrh = vrh->sljedeci;
        free(temp);
    }

    while (pocetak != NULL) {
        Cvor* temp = pocetak;
        pocetak = pocetak->sljedeci;
        free(temp);
    }

    kraj = NULL;
}

int main() {
    int izbor, opcija;

    srand(time(NULL));

    do {
        printf("\n===== GLAVNI IZBORNIK =====\n");
        printf("1. Stog\n");
        printf("2. Red\n");
        printf("0. Izlaz\n");
        printf("Odaberi: ");

        scanf("%d", &izbor);

        switch (izbor) {

        case 1:
            do {
                printf("\n===== STOG =====\n");
                printf("1. Push\n");
                printf("2. Pop\n");
                printf("3. Ispis\n");
                printf("0. Povratak\n");
                printf("Odaberi: ");

                scanf("%d", &opcija);

                switch (opcija) {
                case 1:
                    pushStog();
                    break;

                case 2:
                    popStog();
                    break;

                case 3:
                    ispisStog();
                    break;

                case 0:
                    break;

                default:
                    printf("Neispravan izbor!\n");
                }

            } while (opcija != 0);

            break;

        case 2:
            do {
                printf("\n===== RED =====\n");
                printf("1. Push\n");
                printf("2. Pop\n");
                printf("3. Ispis\n");
                printf("0. Povratak\n");
                printf("Odaberi: ");

                scanf("%d", &opcija);

                switch (opcija) {
                case 1:
                    pushRed();
                    break;

                case 2:
                    popRed();
                    break;

                case 3:
                    ispisRed();
                    break;

                case 0:
                    break;

                default:
                    printf("Neispravan izbor!\n");
                }

            } while (opcija != 0);

            break;

        case 0:
            oslobodi();
            printf("Kraj programa!\n");
            break;

        default:
            printf("Neispravan izbor!\n");
        }

    } while (izbor != 0);

    return 0;
}
