#include "bibl.h"

int main()
{
	jucatori *lista_jucatori = NULL;
	misiuni *stiva_misiuni = NULL;

	bool **matrice_valori = NULL;
	float **cost_linii = NULL;
	float **cost_coloane = NULL;

	int n_val_c = 0, n_val_l = 0;
	int n_cost_l_c = 0, n_cost_l_l = 0;
	int n_cost_v_c = 0, n_cost_v_l = 0;

	// Pas 1.1
	lista_jucatori = citire_jucatori();

	int numar_total_jucatori = 0;
	jucatori *temp = lista_jucatori;
	while (temp != NULL) {
		numar_total_jucatori++;
		temp = temp->next;
	}
	if (lista_jucatori != NULL) {
		scriere_jucatori(lista_jucatori);
	}

	// Pas 1.2
	citire_harta(&matrice_valori, &cost_linii, &cost_coloane, &n_val_c, &n_val_l, &n_cost_l_c,
		     &n_cost_l_l, &n_cost_v_c, &n_cost_v_l);
	scriere_harta(matrice_valori, cost_linii, cost_coloane, n_val_c, n_val_l, n_cost_l_c,
		      n_cost_l_l, n_cost_v_c, n_cost_v_l);

	// Pas 1.3
	stiva_misiuni = citire_misiuni();
	if (stiva_misiuni != NULL) {
		scriere_misiuni(stiva_misiuni);
	}

	// Pas 2.1
	jucator_arbore *radacina_bst = construire_BST(&lista_jucatori);
	jucator_arbore *arbore_concurs = conversie_arbore_concurs(radacina_bst);

	if (arbore_concurs != NULL) {
		scriere_test_2_1(arbore_concurs);
	}

	// Pas 2.2
	int k_jucatori = 0;
	jucator **castigatori_k = NULL;

	if (arbore_concurs != NULL) {
		castigatori_k = scriere_pas_2_2(arbore_concurs, numar_total_jucatori, &k_jucatori);
	}

	// Pas 3
	if (castigatori_k != NULL && stiva_misiuni != NULL) {
		scriere_test_3(castigatori_k, k_jucatori, stiva_misiuni, matrice_valori, cost_linii,
			       cost_coloane, n_val_c, n_val_l, n_cost_l_c, n_cost_l_l, n_cost_v_c,
			       n_cost_v_l);
	}

	// Free
	free_arbore(arbore_concurs);
	free_misiuni(stiva_misiuni);
	free_matrice_bool(matrice_valori, n_val_c);
	free_matrice_float(cost_linii, n_cost_l_c);
	free_matrice_float(cost_coloane, n_cost_v_c);
	free_castigatori(castigatori_k, numar_total_jucatori);

	return 0;
}