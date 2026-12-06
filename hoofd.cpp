// Opdracht 4 - Programmeermethoden - Gomoku
// Auteurs: Jens van der Linden & Thijmen Rosenbrand
// Studentnummers: s5205212 & s5225752
// Compiled met: g++ 13.3.0
// Versie: 1.0
// Laatst aangepast: 07-12-2026

// file hoofd.cc
#include <iostream>
#include "gobord.h"
using namespace std;

// Print an info block with information about the program and the authors
void infoblokje() {
    cout << "-----------------------------------------------------------"
        << endl
        << "Auteurs          | Jens van der Linden | Thijmen Rosenbrand"
        << endl 
        << "-----------------------------------------------------------"
        << endl
        << "Studentnummers   |      s5205212       |     s5225752      "
        << endl
        << "-----------------------------------------------------------"
        << endl
        << "Aankomstjaar     |        2026         |       2026        "
        << endl
        << "-----------------------------------------------------------"
        << endl
        << "Laatst aangepast : 07-12-2026." << endl
        << "Opdracht 4 - Programeermethoden - Gomoku." 
        << endl
        << "-----------------------------------------------------------"
        << endl
        << "lorem ipsum dolor sit amet, consectetur adipiscing elit"
        << endl << endl << endl;
} // infoblock

// Check if a character is a number (0-9)
bool isNummer(char inputChar) {
    return (inputChar >= '0' && inputChar <= '9');
} // isNummer

// Check if a character is a letter (a-z or A-Z)
bool isLetter(char kar) {
    return (kar >= 'a' && kar <= 'z') || (kar >= 'A' && kar <= 'Z');
} // isLetter

// Lees nummer van de gebruiker, met een maximum
int readNummer(int max_num = 10000) {
    int num = 0; // number to return
    int max_num_reached = false; // flag to stop after reaching max_num
    int next_num = 0; // next number to check if it exceeds max_num
    char kar = cin.get(); // get the first character from input
    
    // Remove leading newlines
    while (kar == '\n') {
        kar = cin.get();
    } // while
    while (kar != '\n') { // Read until newline is found
        // Discard numbers after max is reached
        if (isNummer(kar) && !max_num_reached) {
            next_num = num * 10 + kar - '0';
            if (next_num <= max_num) {
                num = next_num;
            } // if
            else {
                max_num_reached = true;
            } // else
        } // if
        kar = cin.get(); // next iteration
    } // while
    return num;
} // readNummer

char getMenuChoice() {
    char choice = cin.get(); // user input for menu choice
    while (!isLetter(choice)) {
        choice = cin.get();	
    } // while

    // Convert choice to lowercase if appliccable
    if (choice >= 'A' && choice <= 'Z') {
        choice += 'a' - 'A'; // A is before a in ASCII
    } // if
    return choice;
} // getMenuChoice

void initialiseerSpel (gobord &Gobord) {
    bool init_snel = true;
    if (init_snel) {
        Gobord.maakGobord(10,6);
        Gobord.zetDoelOpEenRij(4);
        Gobord.speler1 = 'm';
        Gobord.speler2 = 'c';
        return;
    }
    // Grootte bord
    cout << "Hoe hoog is het bord?" << endl << ">";
    int nieuweHoogte = readNummer();
    cout << "Hoe breed is het bord?" << endl << ">";
    int nieuweBreedte = readNummer();
    Gobord.maakGobord(nieuweHoogte,nieuweBreedte);
    
    // n op een rij
    cout << "Tot hoeveel op een rij wordt gespeeld?" << endl << "> ";
    int doelOpEenRij = readNummer();
    Gobord.zetDoelOpEenRij(doelOpEenRij);
    
    // Spelers (computer/mens)
    cout << "Is speler 1 een (M)ens of (C)omputer" << endl << "> ";
    Gobord.speler1 = getMenuChoice();

    cout << "Is speler 2 een (M)ens of (C)omputer" << endl << "> ";
    Gobord.speler2 = getMenuChoice();
} // initialiseerSpel

void speelZet (gobord &Gobord, char kleur) {
    int hoogte, breedte;
    while (true) {
        cout << "Welke rij?" << endl << "> ";
        hoogte = readNummer(Gobord.hoogte - 1);
        cout << "Welke kolom?" << endl << "> ";
        breedte = readNummer(Gobord.breedte - 1);
        if (Gobord.isBezet(hoogte, breedte)) {
            cout << "Vakje is al bezet!" << endl;
        } // if
        else {
            Gobord.speelZet(hoogte, breedte, kleur);
            break; // valide input, stop de loop
        } // else
    } // while
} // speelZet

// Functie om de mens een zet te laten doen.
// Return is voor de stop functie
bool VraagMensMenu(gobord &Gobord, char speelKleur) {
    cout << "-------------------< Menu >-------------------" << endl;
    cout << "[Z]et, [S]top, [T]erug" << endl;
    char choice = getMenuChoice();
    switch (choice) {
    case 'z':
        speelZet(Gobord, speelKleur);
        break;
    case 's':
        return true;
        break;
    case 't':
        Gobord.neemZetTerug();
        Gobord.neemZetTerug();
        Gobord.print();
        return VraagMensMenu(Gobord,speelKleur);
        break;
    default:
        cout << "Ongeldige keuze: " << choice << endl;
    } // switch
    return false;
} // VraagMensMenu

bool isSpelAfgelopen (gobord &Gobord) {
    zet* ptr = Gobord.Stapel.krijgBovensteZet();
    // als het de nullptr staat er niks op het bord, dus kan het niet afgelopen zijn.
    if (ptr == nullptr) {
        return false;
    } // if
    // krijgt het laatst gespeelde vakje
    vakje* vakje = Gobord.krijgVakje(ptr->x, ptr->y);
    if (Gobord.maaktZetXOpEenRij(vakje)) {
        return true;
    } // if
    // als het bord vol is eindigt het spel
    if (Gobord.gespeeldeZetten >= Gobord.breedte * Gobord.hoogte) {
        return true;
    } // if
    return false;
} // isSpelAfgelopen

void gameLoop (gobord &Gobord) {
    bool stop = false; // flag om het programma te stoppen
    char choice; // input voor menukeuze
    bool speler1AanHetSpelen = true;
    while (true) {
        if (isSpelAfgelopen(Gobord)) {
            cout << "HET SPEL IS AFGELOPEN" << endl;
            break;
        }
        Gobord.print( );
        if (speler1AanHetSpelen) {
            if (Gobord.speler1 == 'm') {
                stop = VraagMensMenu(Gobord, Gobord.speler1Kleur);
            } // if
            else {
                Gobord.randomZet(Gobord.speler1Kleur);
            } // else
        } // if
        else {
            if (Gobord.speler2 == 'm') {
                stop = VraagMensMenu(Gobord, Gobord.speler2Kleur);
            } // if
            else {
                Gobord.randomZet(Gobord.speler2Kleur);
            } // else
        } // else
        
        if (stop) { // gebruiker wil stoppen
            cout << "Weet je zeker dat je wilt stoppen? (J/N)" << endl;
            choice = getMenuChoice();
            if (choice == 'j') {
                return; // stop de game loop
            } // if
            else {
                stop = false; // reset de stop flag
            } // else
        } // if
        speler1AanHetSpelen = !speler1AanHetSpelen;
    } // while
}

int main ( ) {
    gobord Gobord;
    infoblokje();
    initialiseerSpel(Gobord);

    gameLoop(Gobord);

    cout << "Spel afgelopen." << endl;
    Gobord.verwijderGobord();
    return 0;
}//main
