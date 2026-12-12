Functia citire_jucatori citeste pe linii si dupa desparte pana la ";" si apoi prelucreaza datele.

Functia citire_harta citeste caracter cu caracter iar in functie de ce linie se afla insereaza in matrici diferite.
De asemenea daca se afla pe linie para un numar este inserat in matricea de valori urmatorul in matricea de cost.
(indexarea este facuta de la 0)

Fuctia citire_misiuni citeste la fel ca citire_jucatori linie cu linie folosnd un buffer si desparte pana la ";".

Tipul structurii arbore este 0 pentru jucator si 1 pentru lupta.

Functia conversie_arbore_concurs ruleaza in sdr cautand un nod care are fiu in ambele parti sau doar in una si dupa se aplica regula din cerinta.

Functia lupte simuleaza luptele in SDR, fiecare jucator care pierde este adaugat intr o coada si la final si ultimul ramas.

In rezolvare_pas_2_2 se sorteaza coada si apoi se scriu cei mai mari k jucatori.

Complexitatea acestor functii este de nlogn in caz favorabil si n^2 in caz nefavorabil.

Functia A_star verifica mai intai daca poitia de start si de final sunt accesibile.
Apoi creeaza o matrice de costuri si o matrice de tracking a parintilor.
Folosim un minHeap pentru a extrage mereu nodul cel mai mic, calculand distanta cu formula din cerinta.
Pentru toti vecinii se verifica limitele sau obstacolele si daca poate face pasul.
Daca ajunge la final prin backtracking se reconstituie drumul.