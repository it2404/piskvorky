#include <stdio.h>
#include <stdlib.h>

// Definice konstant pro snadnou úpravu pravidel hry
#define SIZE 15   // Velikost herní desky (15x15)
#define WIN 5    // Počet symbolů v řadě potřebných k vítězství
#define MIN 1    // Minimální hodnota vstupu od uživatele

// Struktura pro uchování souřadnic tahu
typedef struct {
    int row;
    int column;
} COORDINATES;

// Funkce pro vyčištění bufferu po zadání vstupu
// Vrací počet znaků, které v bufferu zbyly (pomáhá detekovat nevalidní vstup)
int buffer() {
    int character = 0;
    while (getchar() != '\n') {
        character++;
    }
    return character;
}

// Funkce pro ošetřený vstup od hráče
int input(const char *text1, const char *text2) {
    int number = 0;
    int character;

    printf("%s is playing\n", text1);
    do {
        printf("Enter %s:\n", text2);

        // Načtení čísla a kontrola, zda uživatel nezadal nesmysly (písmena, mimo rozsah)
        scanf("%d", &number);
        character = buffer();

        if (character != 0 || number < MIN || number > SIZE) {
            printf("You entered the wrong input.\n");
        }

    } while (character != 0 || number < MIN || number > SIZE);

    return number;
}

// Vykreslení horního záhlaví tabulky s čísly sloupců
void header() {
    printf("              N O U G T S A N D C R O S S E S\n");
    printf("--|------------------------------------------------------------\n");
    printf("--|  1|  2|  3|  4|  5|  6|  7|  8|  9| 10| 11| 12| 13| 14| 15|\n");
    printf("--|------------------------------------------------------------\n");
}

// Funkce pro vykreslení aktuálního stavu herní desky
void tablePrinter(const char p[SIZE][SIZE]) {

    for (int i = 0; i < SIZE; i++) {
        // Číslování řádků na začátku
        printf("%2d|", i + 1);

        for (int j = 0; j < SIZE; j++) {
            // Pokud je v poli 0, vykreslí se mezera, jinak symbol (X/O)
            char c = (p[i][j] == 0) ? ' ' : p[i][j];
            printf(" %c |", c);
        }

        // Oddělovač řádků
        printf("\n--|");
        for (int k = 0; k < SIZE; k++) {
            printf("----");
        }
        printf("\n");
    }
}

// Funkce pro kontrolu vítězství (zatím implementována horizontála a vertikála)
int checkWin(char table[SIZE][SIZE], int row, int col, char symbol) {

    int count = 0;

    // Kontrola vítězství v aktuálním řádku
    for (int j = 0; j < SIZE; j++) {
        if (table[row][j] == symbol) {
            count++;
            if (count == WIN) return 1;
        } else count = 0;
    }

    count = 0;

    // Kontrola vítězství v aktuálním sloupci
    for (int i = 0; i < SIZE; i++) {
        if (table[i][col] == symbol) {
            count++;
            if (count == WIN) return 1;
        } else count = 0;
    }

    return 0; // Žádné vítězství nenalezeno
}

int main(void) {

    char table[SIZE][SIZE] = {0}; // Inicializace herního pole nulami
    COORDINATES coordinates;
    int turn = 0;                 // Počítadlo tahů
    char symbol;                  // 'X' nebo 'O'
    char *player;                 // Textový název hráče

    // Hlavní herní smyčka
    while (1) {

        // Střídání hráčů na základě parity tahu
        if (turn % 2 == 0) {
            symbol = 'X';
            player = "Cross";
        } else {
            symbol = 'O';
            player = "Circle";
        }

        header();
        tablePrinter(table);

        // Smyčka pro zadání souřadnic (opakuje se, pokud je pole obsazené)
        do {
            coordinates.row = input(player, "row") - 1;       // -1 kvůli indexování od 0
            coordinates.column = input(player, "column") - 1;

            if (table[coordinates.row][coordinates.column] != 0) {
                printf("Field already taken!\n");
            }

        } while (table[coordinates.row][coordinates.column] != 0);

        // Zapsání symbolu do pole
        table[coordinates.row][coordinates.column] = symbol;

        // Kontrola, zda aktuální tah nebyl vítězný
        if (checkWin(table, coordinates.row, coordinates.column, symbol)) {
            header();
            tablePrinter(table);
            printf("%s wins!\n", player);
            break; // Ukončení hry
        }

        turn++; // Další tah
    }

    return 0;
}