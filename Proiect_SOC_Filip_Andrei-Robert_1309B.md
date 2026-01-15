# Proiect SOC
- Facultatea de Automatica si Calculatoare, Universitatea Tehnica "Gheorghe Asachi", Iasi
- Specializarea: Calculatoare si Tehnologia Informatiei
- Student: Andrei-Robert Filip
- Grupa: 1309B
- An studiu: III
- Profesor coordonator: S.l. dr. ing. Alexandru Theodor Cristian Barleanu

## Introducere
    Proiectul demonstreaza interoperabilitatea limbajelor C si Assembly prin implementarea unui program principal (main) scris in limbaj de asamblare pentru arhitectura AVR 8-BIT, care apeleaza functii dintr-o librarie scrisa in C (lib.c).

## Structura proiectului
    Workspace-ul aplicatiei (denumit ProiectSOC) este alcatuit din doua proiecte distincte: unul destinat pentru construirea bibliotecii de functii si unul destinat pentru aplicatia finala.

## Target
    Proiectul este configurat pentru placuta ATMEGA1280 Microchip si foloseste setul de instructiuni AVR, specific microcontrolerelor Atmel AVR pe 8 biti.

## Stack
- IDE: [IAR Embedded Workbench](https://www.iar.com/embedded-development-tools/iar-embedded-workbench)
- Compilator C: [IAR GCC C/C++ Compiler](https://wwwfiles.iar.com/AVR/webic/doc/EWAVR_CompilerGuide.pdf)
- Asamblor: [IAR Assembler](https://wwwfiles.iar.com/arm/webic/doc/ewarm_assemblerreference.enu.pdf)
- Linker: [IAR Linker and Library Tools](https://wwwfiles.iar.com/r32c/xlink.ENU.pdf)

## Modulul C
    Modulul Lib_C este alcatuit din fisierul lib.c si implementeaza doua functii (modulo si dividedBy) care opereaza pe tipul de date  int16_t.

### Functia modulo
    Functia `modulo(lhs, rhs)` intoarce restul impartirii dintre cele doua argumente (lhs % rhs). 
    Functia nu verifica daca parametrul rhs este diferit de 0, deci pentru `rhs == 0` este undefined behaviour.

```c
#include <stdint.h>

__root int16_t modulo(int16_t lhs, int16_t rhs)
{
  return lhs % rhs;
}
```

### Functia dividedBy
    Functia `dividedBy(num, div)` verifica daca parametrul `num` este multiplul parametrului `div`.
    Functia intoarce `1` daca `num` este multiplul lui `div`, `0` daca conditia este falsa.
    Pentru `div == 0`, functia intoarce un codul de eroare `-1`.

```c
__root int16_t dividedBy(int16_t num, int16_t div) 
{
    if (div == 0) 
    {
        return -1;
    }

    retur n ((num % div) == 0) 
}
```

## Modulul ASM
    Modulul Main_Asm cuprinde punctul de intrare al programului, functia `main`. Modulul demonstreaza interoperabilitatea cu limbajul `C`, prin apelarea celor doua functii definite in modulul Lib_C.

### Functia main
    Functia main incarca parametrii si apeleaza cele doua functii, `modulo` si `dividedBy`. Conform [AVR Calling Convention](https://www.nongnu.org/avr-libc/user-manual/FAQ.html#faq_reg_usage), primul parametru este incarcat in registrii R16 (low byte) si R17 (high byte), iar al doilea parametru in registrii R18 (low byte) si R19 (hish byte). Rezultatul apelului se afla in registrii R16, R17.

```asm
main:

        ; Param 1
        LDI     R16, 15         ; lowest byte
        LDI     R17,  0         ; highest byte 

        ; Param 2
        LDI     R18, 4          ; lowest byte
        LDI     R19, 0          ; highest byte

        CALL   modulo           ; Rezulatul se afla in r16,r17

        ; Param 1
        LDI     R16, 65         ; lowest byte
        LDI     R17,  0         ; highest byte 

        ; Param 2
        LDI     R18, 5          ; lowest byte
        LDI     R19, 0          ; highest byte

        CALL    dividedBy
        
 loop:
        RJMP    loop
        END

```

