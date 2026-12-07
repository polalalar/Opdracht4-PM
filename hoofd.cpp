// Opdracht 4 - Programmeermethoden - Gomoku
// Auteurs: Jens van der Linden & Thijmen Rosenbrand
// Studentnummers: s5205212 & s5225752
// Compiled met: g++ 13.3.0
// Versie: 1.0
// Laatst aangepast: 07-12-2026

// file hoofd.cc
#include <iostream>
#include <fstream>
#include <climits>
#include "gobord.h"
using namespace std;

// Print een infoblokje met informatie van de mensen die het programma gemaakt hebben.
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
        << "BESCHRIJVING" //TODO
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

// Krijgt een (kleine) letter die gebruikt kan worden voor de cases.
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

// Vragen die gesteld worden aan de gebruiker om het spel op te bouwen
void initialiseerSpel (gobord &Gobord) {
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

// Functie zodat de gebruiker op een bepaalde plek een zet kan spelen.
// Als de gebruiker op een bezet vakje iets neer wil zetten, 
// dan wordt er een nieuwe positie gevraagt.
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

// Functie die help om te kijken of het spel is afgelopen en waarom.
// 0 = spel niet afgelopen
// 1 = speler 1 wint
// 2 = speler 2 wint
// 3 = gelijkspel
int isSpelAfgelopen (gobord &Gobord,bool speler1AanHetSpelen) {
    zet* ptr = Gobord.Stapel.krijgBovensteZet();
    // als het de nullptr staat er niks op het bord, dus kan het niet afgelopen zijn.
    if (ptr == nullptr) {
        return 0;
    } // if
    if (Gobord.speldoelBereikt(ptr->x, ptr->y)) {
        // als dit waar is heeft speler 2 gewonnen want die heeft de laatste zet gedaan.
        if (speler1AanHetSpelen) {
            return 2;
        } // if
        else {
            return 1;
        } // else
    } // if
    // als het bord vol is eindigt het spel
    if (Gobord.gespeeldeZetten >= Gobord.breedte * Gobord.hoogte) {
        return 3;
    } // if
    return 0;
} // isSpelAfgelopen

// Hulp functie zodat je een groter getal dan 9 kan putten in een output file.
void printNummer(int nummer, ofstream &output) {
    if (nummer >= 10) {
        printNummer((nummer/10), output);
    } // if
    output.put('0' + (nummer%10));
} // printNummer

// Functie die spellen kan simuleren
void simuleerSpellen (gobord &Gobord, bool startSpeler) {
    int maxZetten = Gobord.hoogte*Gobord.breedte;
    // Leest in hoeveel potjes moeten gesimuleerd worden.
    cout << "Hoeveel spellen wilt u simuleren? (Max: 100000)" << endl << "> ";
    int spellen = readNummer(100000);
    cout << "Simulatie van " << spellen << " spellen gestart..." << endl;
    // Arrays om de uitslag van iedere simulatie op te slaan.
    int P1WinUitslagen[maxZetten];
    int P2WinUitslagen[maxZetten];
    int GelijkspelUitslagen[maxZetten];
    // Zet de inhoud van alle arrays op 0.
    for (int i = 0; i < maxZetten; i++) {
        P1WinUitslagen[i] = 0;
        P2WinUitslagen[i] = 0;
        GelijkspelUitslagen[i] = 0;
    } // for
    for (int i = 0; i < spellen; i++) {
        bool speler1AanHetSpelen = startSpeler;
        int startAantalZetten = Gobord.gespeeldeZetten;
        srand(i);
        int uitslag = isSpelAfgelopen(Gobord, speler1AanHetSpelen);
        // speel tot het spel klaar is
        while (uitslag == 0) {
            if (speler1AanHetSpelen) {
                Gobord.randomZet(Gobord.speler1Kleur);
            } // if
            else {
                Gobord.randomZet(Gobord.speler2Kleur);
            } // else
            // !speler1AanHetSpelen omdat de speler die speelt steeds wisselt
            speler1AanHetSpelen = !speler1AanHetSpelen;
            uitslag = isSpelAfgelopen(Gobord, speler1AanHetSpelen);
        } // while
        // - 1 omdat het spel niet klaar is na 0 zetten.
        switch (uitslag) {
        case 1:
            P1WinUitslagen[Gobord.gespeeldeZetten - 1]++;
            break;
        case 2:
            P2WinUitslagen[Gobord.gespeeldeZetten - 1]++;
            break;
        case 3:
            GelijkspelUitslagen[Gobord.gespeeldeZetten - 1]++;
            break;
        } // switch

        // Neem de gespeelde zetten terug.
        while (Gobord.gespeeldeZetten > startAantalZetten) {
            Gobord.neemZetTerug();
        } // while
    } // for

    // Schrijft de data naar de output file.
    ofstream output ("stats.txt", ios::out);
    for (int i = 0; i < maxZetten; i++) {
        printNummer(i + 1, output);
        output.put(' ');
        printNummer(P1WinUitslagen[i], output);
        output.put(' ');
        printNummer(P2WinUitslagen[i], output);
        output.put(' ');
        printNummer(GelijkspelUitslagen[i], output);
        output.put('\n');
    } // for

    cout << "Simulatie voltooid, resultaten opgeslagen in stats.txt" << endl;
    output.close();
} // simuleerZetten

// Functie om de mens een zet te laten doen.
// Return is voor de stop functie.
bool VraagMensMenu (gobord &Gobord, char speelKleur, bool speler1AanHetSpelen) {
    long long vervolgspellen = 0;
    cout << "-------------------< Menu >-------------------" << endl;
    cout << "[Z]et, [T]erug, S[i]muleer, [V]ervolgspellen, [S]top" << endl;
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
        return VraagMensMenu(Gobord, speelKleur, speler1AanHetSpelen);
    case 'i':
        simuleerSpellen(Gobord, speler1AanHetSpelen);
        return VraagMensMenu(Gobord, speelKleur, speler1AanHetSpelen);
    case 'v':
        vervolgspellen = Gobord.vervolgSpellen();
        if (vervolgspellen == LLONG_MAX) {
            cout << "Aantal mogelijke vervolg spellen is te groot om te berekenen." << endl;
        } // if
        else {
            cout << "Aantal mogelijke vervolg spellen: " << vervolgspellen << endl;
        } // else
        return VraagMensMenu(Gobord, speelKleur, speler1AanHetSpelen);
    default:
        cout << "Ongeldige keuze: " << choice << endl;
    } // switch
    return false;
} // VraagMensMenu

// Functie die de gameloop doet en checkt of het spel klaar is.
// Zorgt er ook voor dat de gebruiker zetten kunnen doen.
void gameLoop (gobord &Gobord) {
    bool stop = false; // Flag om het programma te stoppen.
    char choice; // Input voor menukeuze.
    bool speler1AanHetSpelen = true;
    while (true) {
        Gobord.print( );
        if (isSpelAfgelopen(Gobord,speler1AanHetSpelen) != 0) {
            cout << "HET SPEL IS AFGELOPEN" << endl;
            break;
        } // if
        // If statements zodat als de gebruiker een mens is ze zelf de input kunnen doen.
        if (speler1AanHetSpelen) {
            if (Gobord.speler1 == 'm') {
                stop = VraagMensMenu(Gobord, Gobord.speler1Kleur, speler1AanHetSpelen);
            } // if
            else {
                Gobord.randomZet(Gobord.speler1Kleur);
            } // else
        } // if
        else {
            if (Gobord.speler2 == 'm') {
                stop = VraagMensMenu(Gobord, Gobord.speler2Kleur, speler1AanHetSpelen);
            } // if
            else {
                Gobord.randomZet(Gobord.speler2Kleur);
            } // else
        } // else
        
        if (stop) { // Gebruiker wil stoppen.
            cout << "Weet je zeker dat je wilt stoppen? (J/N)" << endl;
            choice = getMenuChoice();
            if (choice == 'j') {
                return; // Stop de game loop.
            } // if
            else {
                stop = false; // Reset de stop flag.
            } // else
        } // if
        speler1AanHetSpelen = !speler1AanHetSpelen;
    } // while
} // gameLoop

// Functie die alles aanroept en start.
int main ( ) {
    gobord Gobord;
    infoblokje();
    initialiseerSpel(Gobord);

    gameLoop(Gobord);

    cout << "Spel afgelopen." << endl;
    Gobord.verwijderGobord();
    return 0;
} // main
