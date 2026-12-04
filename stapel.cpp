#include "stapel.h"

item::item () {
    volgende = nullptr;
    info = nullptr;
}

item::item (vakje* vakje) {
    volgende = nullptr;
    info = vakje;
} // item::item


stapel::stapel () {
    bovenste = nullptr;
} // stapel::stapel

bool stapel::isLeeg () {
    return (bovenste == nullptr);
} // stapel::isLeeg

void stapel::plaats (vakje* vakje) {
    item* temp = new item;
    temp->info = vakje;
    temp->volgende = bovenste;
    bovenste = temp;
} // stapel::plaats

void stapel::haal (vakje* &vakje) {
    if (isLeeg()) {
        return;
    } // if
    item* temp = bovenste;
    vakje = bovenste->info;
    bovenste = bovenste->volgende;
    delete temp;
} // stapel::haal