#include <stdio.h>
#include "menu.h"
#include <stdlib.h>
#include "deroulementJeu.h"
#include <time.h>


int main() {
    srand(time(NULL)); // initialiser le générateur de nombres aléatoires
    lancerMenuPrincipal();
    return 0;
}
