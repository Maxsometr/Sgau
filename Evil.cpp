#include "Evil.h"

Evil::Evil() {
    name = "Злодей";
    health = 10;
    damage = 5;
    armor = 3;
}

Evil::Evil(std::string n) : Evil() {
    name = n;
}

Evil::Evil(std::string n, unsigned int d) : Evil(n) {
    damage = d;
}

Evil::Evil(std::string n, unsigned int d, unsigned int h) : Evil(n, d) {
    health = h;
}

Evil::Evil(std::string n, unsigned int d, unsigned int h, unsigned int a) : Evil(n, d, h) {
    armor = a;
}
