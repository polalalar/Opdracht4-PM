// file stapel.cpp

#include <iostream>
using namespace std;
#include "stapel.h"

item::item () {
    beneden = nullptr;
    info = nullptr;
} // item

stapel::stapel () {
    bovenste = nullptr;
} // stapel::stapel

bool stapel::isLeeg () {
    return (bovenste == nullptr);
} // stapel::isLeeg

void stapel::plaats (int x, int y) {
    zet* nieuweZet = new zet;
    nieuweZet->x = x;
    nieuweZet->y = y;

    item* temp = new item;
    temp->info = nieuweZet;
    temp->beneden = bovenste;
    bovenste = temp;
} // stapel::plaats

void stapel::haalBovensteWeg () {
    if (isLeeg()) {
        return;
    } // if
    item* temp = bovenste;
    delete temp->info;
    bovenste = bovenste->beneden;
    delete temp;
} // stapel::haalBovensteWeg

stapel::~stapel () {
    while (bovenste != nullptr) {
        haalBovensteWeg();
    } // while
} // stapel::~stapel

zet* stapel::krijgBovensteZet () {
    if (bovenste == nullptr) {
        return nullptr;
    } // if
    zet* ptr = bovenste->info;
    return ptr;

} // stapel::krijgBovensteZet