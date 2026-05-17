# Simulator de Stocare Moleculara

Proiect C++ care simuleaza stocarea datelor in secvente ADN, convertind text in nucleotide (A, C, G, T) si invers.

## Cum functioneaza

Fiecare caracter din text are 8 biti. Cei 8 biti sunt impartiti in 4 perechi de cate 2, iar fiecare pereche devine o nucleotida:

```
00 -> A  |  01 -> C  |  10 -> G  |  11 -> T
```

Exemplu: litera `H` (ASCII 72 = 01001000)
```
01 -> C  |  00 -> A  |  10 -> G  |  00 -> A  =>  CAGA
```

## Optiuni meniu

1. **Codare text -> ADN** – converteste un text in secventa ADN, cu optiune de afisare pas cu pas
2. **Decodare ADN -> text** – converteste o secventa ADN inapoi in text
3. **Cautare in secventa ADN** – cauta un cuvant in catena ADN si afiseaza toate pozitiile
4. **Complement ADN** – genereaza complementul unei secvente (A<->T, C<->G)
5. **Statistici secventa ADN** – afiseaza numarul si procentul fiecarei nucleotide + raport GC/AT
6. **Vizualizare date sesiune** – afiseaza textul si secventa ADN din operatia curenta
7. **Despre aplicatie** – explicatie scurta a algoritmului
0. **Iesire**

## Fisiere

```
main.cpp						 # codul sursa
README.md                        # acest fisier
```