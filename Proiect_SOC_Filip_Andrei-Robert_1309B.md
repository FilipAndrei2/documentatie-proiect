# Proiect SOC  

**Interoperabilitate C – Assembly pe arhitectura AVR 8-BIT**

- **Facultatea**: Automatica si Calculatoare  
- **Universitatea**: Universitatea Tehnica „Gheorghe Asachi” din Iasi  
- **Specializarea**: Calculatoare si Tehnologia Informatiei  
- **Disciplina**: Structura si Organizarea Calculatoarelor
- **Student**: Andrei-Robert Filip  
- **Grupa**: 1309B  
- **An de studiu**: III  
- **Profesor coordonator**: S.l. dr. ing. Alexandru Theodor Cristian Bârleanu  

---

## 1. Introducere

Prezentul proiect are ca scop demonstrarea interoperabilității dintre limbajul C și limbajul de asamblare (Assembly) în contextul dezvoltării de aplicații pentru sisteme embedded, utilizând arhitectura AVR pe 8 biți.

Proiectul implementează un program în care punctul de intrare (`main`) este scris în limbaj Assembly, iar logica aplicației este realizată prin intermediul unor funcții definite într-o bibliotecă scrisă în limbajul C.

Această abordare este frecvent utilizată în aplicațiile embedded, unde controlul hardware-ului necesită cod de nivel jos, iar prelucrarea logică este mai eficient realizată în limbaje de nivel înalt.

---

## 2. Obiectivele proiectului

Obiectivele principale ale proiectului sunt:
- înțelegerea modului de lucru cu arhitectura AVR 8-BIT;
- utilizarea calling convention-ului AVR;
- realizarea interoperabilității între C și Assembly;
- organizarea modulară a codului sursă;
- utilizarea corectă a registrelor și a tipurilor de date pe 16 biți;
- dezvoltarea și testarea unui proiect embedded în IAR Embedded Workbench.

---

## 3. Arhitectura AVR 8-BIT

### 3.1 Prezentare generală

Arhitectura AVR este o arhitectură de tip RISC (Reduced Instruction Set Computer), caracterizată prin:
- set redus de instrucțiuni;
- execuție rapidă (majoritatea instrucțiunilor se execută într-un singur ciclu);
- registre generale accesibile direct.


### 3.2 Microcontrolerul ATMEGA1280

Proiectul este configurat pentru microcontrolerul ATMEGA1280, care dispune de:
- arhitectură pe 8 biți;
- 128 KB memorie Flash;
- 8 KB memorie SRAM;
- 4 KB EEPROM;
- 32 de registre generale (R0–R31).

---

## 4. Structura proiectului

Workspace-ul aplicației, denumit **ProiectSOC**, este organizat în două proiecte distincte: unul destinat pentru construirea bibliotecii de functii si unul destinat pentru aplicatia finala.

Această structură permite o separare clară între logica aplicației și codul de control de nivel jos.

---

## 5. Stack software și toolchain

### 5.1 IDE

- **IAR Embedded Workbench for AVR**

IDE-ul oferă suport complet pentru:
- compilare C;
- asamblare;
- link-editare;
- debugging.

### 5.2 Compilator, asamblor și linker

- **Compilator C**: IAR GCC C/C++ Compiler  
- **Asamblor**: IAR Assembler  
- **Linker**: IAR Linker and Library Tools  

Acest toolchain respectă ABI-ul AVR, facilitând interoperabilitatea între limbajele utilizate.
Pentru mai multe informatii despre toolchain, verifica **Linkuri Externe**

---

## 6. Calling Convention AVR

Calling convention-ul AVR stabilește modul de transmitere a parametrilor și a valorilor returnate.

În cadrul acestui proiect:
- parametrii de tip `int16_t` sunt transmiși prin registre;
- valoarea returnată este stocată în registrele R16 și R17.

### Alocarea registrelor

| Element | Registre |
|-------|----------|
| Parametru 1 | R16 (low), R17 (high) |
| Parametru 2 | R18 (low), R19 (high) |
| Valoare returnată | R16, R17 |

---

## 7. Modulul C – Lib_C

### 7.1 Descriere generală

Modulul Lib_C conține funcții aritmetice implementate în limbaj C, care operează pe tipul de date `int16_t`.

Funcțiile sunt marcate cu atributul `__root` pentru a preveni eliminarea acestora de către linker.

---

### 7.2 Funcția `modulo`

Funcția `modulo(lhs, rhs)` calculează restul împărțirii dintre două numere întregi pe 16 biți.

Funcția nu verifică dacă `rhs` este zero, caz în care comportamentul este nedefinit.

```c
#include <stdint.h>

__root int16_t modulo(int16_t lhs, int16_t rhs)
{
    return lhs % rhs;
}
```

### 7.3 Functia `dividedBy`

Functia `dividedBy(num, div)` verifica daca `num` este multiplul de `div`.
Valori returnate:
- `1` - contitia este adevarata
- `0` - conditia este falsa
- `-1` - eroare (divizor egal cu zero)

---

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

---

## 8  Modulul ASM - Main_Asm

### 8.1 Descriere generala

Modulul Main_Asm cuprinde punctul de intrare al programului, functia `main`. 
Modulul demonstreaza interoperabilitatea cu limbajul `C`, prin apelarea celor doua functii definite in modulul Lib_C.

---

### 8.2 Functia main

Functia main incarca parametrii si apeleaza cele doua functii, `modulo` si `dividedBy`. Conform [AVR Calling Convention](https://www.nongnu.org/avr-libc/user-manual/FAQ.html#faq_reg_usage), primul parametru este incarcat in registrii R16 (low byte) si R17 (high byte), iar al doilea parametru in registrii R18 (low byte) si R19 (high byte). 

Rezultatul apelului se afla in registrii R16, R17.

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

---

## 8.3 Linkuri externe
- [IAR Embedded Workbench](https://www.iar.com/embedded-development-tools/iar-embedded-workbench)
- [IAR GCC C/C++ Compiler](https://wwwfiles.iar.com/AVR/webic/doc/EWAVR_CompilerGuide.pdf)
- [IAR Assembler](https://wwwfiles.iar.com/arm/webic/doc/ewarm_assemblerreference.enu.pdf)
- [IAR Linker and Library Tools](https://wwwfiles.iar.com/r32c/xlink.ENU.pdf)
