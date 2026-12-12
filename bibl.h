#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { NEUTRALITATE, REINCERCARE, RENASTERE } abili;

typedef struct {
	char *prenume_nume;
	float energie;
	int id;
	abili abilitate;
} jucator;

typedef struct nod_juc {
	jucator juc;
	struct nod_juc *next;
} jucatori;

typedef struct arbore {
	int tip; // 0 jucator / 1 lupta
	jucator juc;
	struct arbore *stanga;
	struct arbore *dreapta;
} jucator_arbore;

typedef struct {
	int start[2];
	int final[2];
} misiune;

typedef struct nod_mis {
	misiune mis;
	struct nod_mis *next;
} misiuni;

typedef struct {
	int x, y;
	float f, g;
} AStarNode;

typedef struct {
	AStarNode *elemente;
	int size;
	int capacity;
} MinHeap;

// Pas 1.1
jucatori *citire_jucatori();
void scriere_jucatori(jucatori *head);

// Pas 1.2
void citire_harta(bool ***matrice_valori, float ***cost_linii, float ***cost_coloane, int *n_val_c, int *n_val_l, int *n_cost_l_c, int *n_cost_l_l, int *n_cost_v_c, int *n_cost_v_l);
void scriere_harta(bool **matrice_valori, float **cost_linii, float **cost_coloane, int n_val_c, int n_val_l, int n_cost_l_c, int n_cost_l_l, int n_cost_v_c, int n_cost_v_l);

// Pas 1.3
misiuni *citire_misiuni();
void scriere_misiuni(misiuni *head);

// Pas 2.1
jucator_arbore *construire_BST(jucatori **head_coada);
jucator_arbore *conversie_arbore_concurs(jucator_arbore *vechi);
void afisare_nod(jucator_arbore *nod, FILE *file);
void parcurgere_SDR(jucator_arbore *radacina, FILE *file);
void scriere_test_2_1(jucator_arbore *radacina);

// Pas 2.2
jucator **scriere_pas_2_2(jucator_arbore *radacina_turneu, int numar_total_jucatori, int *k_final);

// Pas 3
void A_star(jucator j, misiune m, bool **matrice_valori, float **cost_linii, float **cost_coloane, int rows, int cols, float min_cost, FILE *out);
void scriere_test_3(jucator **castigatori, int k, misiuni *stiva_misiuni, bool **matrice_valori, float **cost_linii, float **cost_coloane, int n_val_c, int n_val_l, int n_cost_l_c, int n_cost_l_l,
		    int n_cost_v_c, int n_cost_v_l);

// Free
void free_arbore(jucator_arbore *root);
void free_misiuni(misiuni *head);
void free_matrice_float(float **matrice, int rows);
void free_matrice_bool(bool **matrice, int rows);
void free_castigatori(jucator **arr, int n);