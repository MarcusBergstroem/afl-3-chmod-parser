#include "perms.h"

#include <stddef.h>
#include <string.h>

// TODO: Den her funktion virker kun for en utrolig begrænset mængde input (u-r)
//
// Den skulle også gerne virke for:
// - u, g, o
// - + og -
// - r, w, x, rw, rx, wx, rwx (eller en anden rækkefølge af dem)
bool chmod(const char *input, struct perms_t *perms) {
    if (input == NULL) {
        return false;
    }

    //Jeg finder først hvilken slags bruger som rettighederne skal gælde for, ved at kigge på første plads i input
    const char user = input[0];
    //Her finder jeg om der skal fjernes eller tilføjes rettigheder
    const char operation = input[1];
    //Dette er resten af input, som indeholder r, w og x
    const char *access = input + 2;

    //Masken som jeg bruger på perms->bits senere
    uint32_t mask = 0;

    //Jeg finder længden af min access string, og looper over den
    //I loopet bruger jeg en switch, som gennemgår hver plads i access stringen for hvilke slags rettigheder der skal ændres,
    //og bruger OR bitwise til at tilføje de relevante bits til masken.
    const size_t len = strlen(access);
    for (size_t i = 0; i < len; i++) {
        switch (access[i]) {
            case 'r':
                if (user == 'u') {mask |= USER_READ;}
                if (user == 'g') {mask |= GROUP_READ;}
                if (user == 'o') {mask |= OTHER_READ;}
                if (user == 'a') {mask |= USER_READ | GROUP_READ | OTHER_READ;}
                break;

            case 'w':
                if (user == 'u') {mask |= USER_WRITE;}
                if (user == 'g') {mask |= GROUP_WRITE;}
                if (user == 'o') {mask |= OTHER_WRITE;}
                if (user == 'a') {mask |= USER_WRITE | GROUP_WRITE | OTHER_WRITE;}
                break;

            case 'x':
                if (user == 'u') {mask |= USER_EXECUTE;}
                if (user == 'g') {mask |= GROUP_EXECUTE;}
                if (user == 'o') {mask |= OTHER_EXECUTE;}
                if (user == 'a') {mask |= USER_EXECUTE | GROUP_EXECUTE | OTHER_EXECUTE;}
                break;

        }

    }

    //Her tjekkes der om operationen er postiv eller negativ.
    //Hvis den er positiv, tænder jeg bits med OR
    //Hvis den er negativ, slukker jeg bits med AND og den modsatte maske
    if (operation == '+') {
        perms->bits |= mask;      // tænd bits
    } else if (operation == '-') {
        perms->bits &= ~mask;     // sluk bits
    } else {
        return false;
    }

    // Når man AND'er med en maske med 0'er i, slukker man for enkelte bits
    // Når man OR'er med en maske med 1'er i, tænder man for enkelte bits

    // Hvis OTHER_READ er 0b000'000'100
    // så er ~OTHER_READ  0b111'111'011
    //
    // Eksempel:
    // 0644 og o-r giver 0640
    // og når man &'er med den maske, bliver den mindste bit sat til 0, og de resterende bits forbliver som de er.

    return true;
}
