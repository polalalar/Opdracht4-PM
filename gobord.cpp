// file gobord.cc
#include <iostream>
#include <climits>
#include "gobord.h"

using namespace std;

vakje::vakje ( ) {
    kleur = '.';
    for (int i = 0; i < 8; i++) {
        buren[i] = nullptr;
    } // for
} // vakje::vakje

gobord::gobord ( ) {
    srand(42);
    speler1Kleur = 'O';
    speler2Kleur = 'X';
    gespeeldeZetten = 0;
} //gobord::gobord

vakje* gobord::maakRij (int breedte) {
    vakje* rijIngang = nullptr;
    vakje* vorig_vakje = nullptr;
    for (int i = 0; i < breedte; i++) {
        vakje* nieuw_vakje = new vakje;
        if (i == 0) {
            rijIngang = nieuw_vakje;
            nieuw_vakje->buren[6] = nullptr;
        } // if
        else {
            nieuw_vakje->buren[6] = vorig_vakje;
            vorig_vakje->buren[2] = nieuw_vakje;
        } // else
        vorig_vakje = nieuw_vakje;
    } // for
    return rijIngang;
} // gobord::maakRij

// Note: te lang
// verbind de rijen met elkaar
void gobord::verbindRijen (vakje* ingangBoven,vakje* ingangOnder) {
    // verbind de boven en onderkant
    vakje* BovenHulp = ingangBoven;
    vakje* OnderHulp = ingangOnder;
    for (int i = 0; i < breedte; i++) {
        BovenHulp->buren[4] = OnderHulp;
        OnderHulp->buren[0] = BovenHulp;

        BovenHulp = BovenHulp->buren[2];
        OnderHulp = OnderHulp->buren[2];
    } // for

    // verbind de rijen schuin met elkaar (1,3,5,7)
    // dat is niet nodig als de breedte minder dan 2 is
    if (breedte < 2) {
        return;
    } // if
    vakje* LinksBovenHulp = ingangBoven;
    vakje* LinksOnderHulp = ingangOnder;
    // je weet zeker dat buur[2] bestaat door de if hierboven
    vakje* RechtsBovenHulp = ingangBoven->buren[2];
    vakje* RechtsOnderHulp = ingangOnder->buren[2];

    while (RechtsBovenHulp != nullptr) { // Note: moet met while loop van vis volgens hoorcollege 3/12
        verbindVier(LinksBovenHulp, LinksOnderHulp, RechtsBovenHulp, RechtsOnderHulp);
        // verschuif naar rechts.
        LinksBovenHulp = LinksBovenHulp->buren[2];
        LinksOnderHulp = LinksOnderHulp->buren[2];
        RechtsBovenHulp = RechtsBovenHulp->buren[2];
        RechtsOnderHulp = RechtsOnderHulp->buren[2];
    } // while
} // gobord::verbindRijen

// Note: is makkelijker om de 2 vakjes boven elkaar volledig te verbinden ipv een vierkant, zorgt voor vervelende loops
void gobord::verbindVier (vakje* LinksBoven, vakje* LinksOnder, vakje* RechtsBoven, vakje* RechtsOnder) {
    // LinksBoven <-> RechtsOnder
    LinksBoven->buren[3] = RechtsOnder;
    RechtsOnder->buren[7] = LinksBoven;
    // RechtsBoven <-> LinksOnder
    RechtsBoven->buren[5] = LinksOnder;
    LinksOnder->buren[1] = RechtsBoven;
} // gobord::verbindVier

// Maak een nieuw bord met de gegeven hoogte en breedte.
void gobord::maak (int nieuweHoogte, int nieuweBreedte) {
    hoogte = max(1, nieuweHoogte);
    breedte = max(1, nieuweBreedte);
    vakje* vorigeRijIngang = nullptr;
    for (int i = 0; i < hoogte; i++) {
        vakje* rijPtr = maakRij(breedte);
        if (i == 0) {
            ingang = rijPtr;
        } // if
        else {
            verbindRijen(vorigeRijIngang,rijPtr);
        } // else
        vorigeRijIngang = rijPtr;
    } // for
} // gobord::maak

void gobord::verwijder ( ) {
    cout << "CLEAN UP" << endl;
    if (ingang == nullptr) {
        return;
    } // if
    vakje* nuRij = ingang;
    vakje* volgendeRij = ingang->buren[4];
    verwijderRij(nuRij);
    while (volgendeRij != nullptr) {
        nuRij = volgendeRij;
        volgendeRij = volgendeRij->buren[4];
        verwijderRij(nuRij);;
    } // while
} //gobord::verwijder

// Verwijder een rij van het bord.
void gobord::verwijderRij (vakje* rij) {
    vakje* vorigVakje = nullptr;
    vakje* nuVakje = rij;
    for (int i = 0; i < breedte; i++) {
        vorigVakje = nuVakje;
        nuVakje = nuVakje->buren[2];
        delete vorigVakje;
    } // for
} // gobord::verwijderRij

// Print het bord.
void gobord::print ( ) {
    vakje* huidigeRij = ingang;
    int index = 0; // index voor rijen

    // print nummering van de kolommen
    cout << "   ";
    for (int i = 0; i<breedte; i++) {
        if (i < 10) {
            cout << " " << i << " ";
        } // if
        else {
            cout << i << " ";
        } // else
    } // for
    cout << endl;
    while (huidigeRij != nullptr) {
        if (index < 10) {
            cout << index << "  ";
        } // if
        else {
            cout << index << " ";
        } // else
        printRij(huidigeRij);
        huidigeRij = huidigeRij->buren[4];
        index++;
    } // while
} //gobord::print

// Print een rij van het bord.
void gobord::printRij (vakje* rij) {
    vakje* huidigVakje = rij;

    while (huidigVakje != nullptr) {
        // Print het vakje met het juiste karakter.
        cout << " " << huidigVakje->kleur << " ";
        huidigVakje = huidigVakje->buren[2]; // Volgend vakje
    } // while
    cout << endl;
} // gobord::printRij

// krijg de pointer naar een vakje op de plek (m,n) van het bord.
vakje* gobord::krijgVakje (int m, int n) {
    // check of er naar een niet bestaand vakje wordt gevraagd
    if (m < 0 || m >= hoogte) {
        return nullptr;
    } // if
    if (n < 0 || n >= breedte) {
        return nullptr;
    } // if

    // het vakje dat we zoeken zit in het speel veld.
    vakje* vak = ingang; // hulppointer om naar de juiste plek te lopen
    for (int i = 0; i < m; i++) {
        vak = vak->buren[4]; // naar beneden
    } // for
    for (int i = 0; i < n; i++) {
        vak = vak->buren[2]; // naar rechts
    } // for
    return vak;
} // gobord::krijgVakje

// Check of een vakje op de plek (m,n) van het bord bezet is.
bool gobord::isBezet(int hoogte, int breedte) {
    vakje* vakje = krijgVakje(hoogte, breedte);
    if (vakje == nullptr) {
        return true; // niet bestaand vakje is bezet
    } // if
    if (vakje->kleur == '.') {
        return false;
    } // if
    return true;
} // gobord::isBezet

// Speel een zet op het bord.
void gobord::speelZet(int x, int y, char kleur) {
    if (isBezet(x,y)) {
        return;
    } // if

    vakje* vakje = krijgVakje(x, y);
    vakje->kleur = kleur;
    Stapel.plaats(x,y);
    gespeeldeZetten++;
} // gobord::speelZet

void gobord::randomZet(char kleur) {
    int x = hoogte;
    int y = breedte;
    while (isBezet(x, y)) {
        x = rand() % hoogte;
        y = rand() % breedte;
    } // while
    speelZet(x, y, kleur);
} // gobord::randomZet

// Zet de doelOpEenRij variabele met een geldige waarde
void gobord::zetDoelOpEenRij(int doel) {
    // maximaal de hoogte/breedte van het bord, minimaal 1
    doelOpEenRij = min(max(1, doel), min(hoogte, breedte));
} // gobord::zetDoelOpEenRij

// Wordt gebruikt om te kijken hoeveel van dezelfde kleuren op een lijn zitten
int gobord::loopDirectie(vakje* startVakje, int directie, char kleur) {
    int lengte = 0;
    vakje* hulp = startVakje->buren[directie];
    while (hulp != nullptr && hulp->kleur == kleur) {
        lengte++;
        hulp = hulp->buren[directie];
    } // while
    return lengte;
} // gobord::loopDirectie

bool gobord::speldoelBereikt(int x, int y) {
    vakje* startVakje = krijgVakje(x, y);
    if (startVakje == nullptr) { // check of het vakje bestaat
        return false;
    } // if
    // Check of het vakje een rij compleet maakt in een van de 4 richtingen
    for (int i = 0; i < 4; i++) {
        // Check voor iedere richting ook het tegenovergestelde 
        // + 1 voor gegeven vakje
        int lengte = loopDirectie(startVakje,0 + i,startVakje->kleur) 
        + loopDirectie(startVakje,4 + i,startVakje->kleur) + 1;
        if (lengte >= doelOpEenRij) {
            return true;
        } // if
    } // for
    return false;
} // gobord::speldoelBereikt

// neem de laatste zet terug
void gobord::neemZetTerug () {
    zet* ptr = Stapel.krijgBovensteZet();
    if (ptr == nullptr) {
        return;
    } // if
    vakje* vakje = krijgVakje(ptr->x, ptr->y);
    vakje->kleur = '.';
    Stapel.haalBovensteWeg();
    gespeeldeZetten--;
} // gobord::neemZetTerug

// Check of het spel klaar is (iemand wint of bord is vol)
bool gobord::isKlaar () {
    zet* ptr = Stapel.krijgBovensteZet();
    if (ptr == nullptr) {
        return false;
    } // if
    return (isBordVol() || speldoelBereikt(ptr->x, ptr->y));
} // gobord::isKlaar

// Check of het bord vol is
bool gobord::isBordVol () {
    return (gespeeldeZetten >= breedte * hoogte);
} // gobord::isBordVol


// Functie om het aantal mogelijke vervolg spellen te berekenen
long long gobord::vervolgSpellen() {
    long long vervolgspellen = 0;
    if (isKlaar()) {
        return 1;
    } // if
    for (int h = 0; h < hoogte; h++) {
        for (int b = 0; b < breedte; b++) {
            // Bespaar tijd bij berekenen van veel vervolgspellen.
            if (vervolgspellen == LLONG_MAX) {
                return LLONG_MAX;
            } // if
            if (!isBezet(h, b)) {
                char kleur = '.';
                if (gespeeldeZetten % 2 == 0) {
                    kleur = speler1Kleur;
                } // if
                else {
                    kleur = speler2Kleur;
                } // else
                speelZet(h, b, kleur);

                // Houd rekening met overflow van long long
                long long temp_vervolgspellen = vervolgSpellen();
                if (LLONG_MAX - vervolgspellen < temp_vervolgspellen) {
                    return LLONG_MAX;
                } // if
                vervolgspellen += temp_vervolgspellen;
                neemZetTerug();
            } // if
        } // for
    } // for
    return vervolgspellen;
} // gobord::vervolgSpellen