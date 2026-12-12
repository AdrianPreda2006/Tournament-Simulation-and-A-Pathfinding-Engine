#include "bibl.h"

// Pas 1.1
jucatori *citire_jucatori()
{
	char buffer[1024];
	int id = 0;

	jucatori *head = NULL;
	jucatori *current = NULL;

	FILE *file = fopen("Pas_1/jucatori.csv", "r");

	fgets(buffer, sizeof(buffer), file);

	while (fgets(buffer, sizeof(buffer), file)) {
		buffer[strcspn(buffer, "\n")] = 0;

		jucatori *newNode = (jucatori *)malloc(sizeof(jucatori));
		newNode->next = NULL;

		char *token;
		token = strtok(buffer, ";");

		char nume[100];
		strcpy(nume, token);
		newNode->juc.prenume_nume = (char *)malloc(strlen(nume) + 1);
		strcpy(newNode->juc.prenume_nume, nume);

		token = strtok(NULL, ";");
		newNode->juc.energie = atof(token);

		token = strtok(NULL, ";");
		if (token == NULL) {
			free(newNode);
			continue;
		}
		if (strcmp(token, "NEUTRALITATE") == 0) {
			newNode->juc.abilitate = NEUTRALITATE;
		} else if (strcmp(token, "REINCERCARE") == 0) {
			newNode->juc.abilitate = REINCERCARE;
		} else if (strcmp(token, "RENASTERE") == 0) {
			newNode->juc.abilitate = RENASTERE;
		}

		newNode->juc.id = id++;

		if (head == NULL) {
			head = newNode;
			current = newNode;
		} else {
			current->next = newNode;
			current = newNode;
		}
	}

	fclose(file);
	return head;
}

void scriere_jucatori(jucatori *head)
{
	FILE *file = fopen("Pas_1/test_1_1.csv", "w");

	fprintf(file, "PRENUME NUME;ENERGIE;ABILITATE;ID\n");

	while (head != NULL) {
		fprintf(file, "%s;%.2f;", head->juc.prenume_nume, head->juc.energie);
		if (head->juc.abilitate == NEUTRALITATE) {
			fprintf(file, "NEUTRALITATE;");
		} else if (head->juc.abilitate == REINCERCARE) {
			fprintf(file, "REINCERCARE;");
		} else if (head->juc.abilitate == RENASTERE) {
			fprintf(file, "RENASTERE;");
		}
		fprintf(file, "%d\n", head->juc.id);
		head = head->next;
	}

	fclose(file);
}

// Pas 1.2
void citire_harta(bool ***matrice_valori, float ***cost_linii, float ***cost_coloane, int *n_val_c,
		  int *n_val_l, int *n_cost_l_c, int *n_cost_l_l, int *n_cost_v_c, int *n_cost_v_l)
{
	FILE *file = fopen("Pas_1/harta.txt", "r");

	int ch;
	int linie = 0;

	ch = fgetc(file);
	while (ch != EOF) {
		if (linie % 2 == 0) {
			*matrice_valori =
				(bool **)realloc(*matrice_valori, sizeof(bool *) * (*n_val_c + 1));
			(*matrice_valori)[*n_val_c] = NULL;
			*n_val_l = 0;

			*cost_linii =
				(float **)realloc(*cost_linii, sizeof(float *) * (*n_cost_l_c + 1));
			(*cost_linii)[*n_cost_l_c] = NULL;
			*n_cost_l_l = 0;

			while (ch != '\n' && ch != EOF) {
				while (ch != EOF && ch != '\n' && !isdigit(ch)) {
					ch = fgetc(file);
				}
				if (ch != EOF && isdigit(ch)) {
					float val = 0.0f;
					float fraction = 1.0f;
					bool zecimal = false;

					while (ch != EOF && (isdigit(ch) || ch == '.')) {
						if (ch == '.') {
							zecimal = true;
						} else {
							if (!zecimal) {
								val = (ch - '0') + 10.0f * val;
							} else {
								fraction *= 0.1f;
								val = val + (ch - '0') * fraction;
							}
						}
						ch = fgetc(file);
					}
					if ((*n_val_l + *n_cost_l_l) % 2 == 0) {
						(*matrice_valori)[*n_val_c] = (bool *)realloc(
							(*matrice_valori)[*n_val_c],
							sizeof(bool) * (*n_val_l + 1));
						(*matrice_valori)[*n_val_c][*n_val_l] = (bool)val;
						(*n_val_l)++;
					} else {
						(*cost_linii)[*n_cost_l_c] = (float *)realloc(
							(*cost_linii)[*n_cost_l_c],
							sizeof(float) * (*n_cost_l_l + 1));
						(*cost_linii)[*n_cost_l_c][*n_cost_l_l] = val;
						(*n_cost_l_l)++;
					}
				}
			}
			(*n_val_c)++;
			(*n_cost_l_c)++;
		} else {
			*cost_coloane = (float **)realloc(*cost_coloane,
							  sizeof(float *) * (*n_cost_v_c + 1));
			(*cost_coloane)[*n_cost_v_c] = NULL;
			*n_cost_v_l = 0;

			while (ch != '\n' && ch != EOF) {
				while (ch != EOF && ch != '\n' && !isdigit(ch)) {
					ch = fgetc(file);
				}
				if (ch != EOF && isdigit(ch)) {
					float val = 0.0f;
					float fraction = 1.0f;
					bool zecimal = false;

					(*cost_coloane)[*n_cost_v_c] =
						(float *)realloc((*cost_coloane)[*n_cost_v_c],
								 sizeof(float) * (*n_cost_v_l + 1));
					while (ch != EOF && (isdigit(ch) || ch == '.')) {
						if (ch == '.') {
							zecimal = true;
						} else {
							if (!zecimal) {
								val = (ch - '0') + 10.0f * val;
							} else {
								fraction *= 0.1f;
								val = val + (ch - '0') * fraction;
							}
						}
						ch = fgetc(file);
					}
					(*cost_coloane)[*n_cost_v_c][*n_cost_v_l] = val;
					(*n_cost_v_l)++;
				}
			}
			(*n_cost_v_c)++;
		}

		if (ch == '\n') {
			linie++;
			ch = fgetc(file);
		}
	}

	fclose(file);
}

void scriere_harta(bool **matrice_valori, float **cost_linii, float **cost_coloane, int n_val_c,
		   int n_val_l, int n_cost_l_c, int n_cost_l_l, int n_cost_v_c, int n_cost_v_l)
{
	FILE *file = fopen("Pas_1/test_1_2.txt", "w");

	for (int i = 0; i < n_val_c; i++) {
		for (int j = 0; j < n_val_l; j++) {
			fprintf(file, "%d", matrice_valori[i][j]);
			if (j < n_val_l - 1)
				fprintf(file, " ");
		}
		fprintf(file, "\n");
	}

	for (int i = 0; i < n_cost_v_c; i++) {
		for (int j = 0; j < n_cost_v_l; j++) {
			fprintf(file, "%.2f", cost_coloane[i][j]);
			if (j < n_cost_v_l - 1)
				fprintf(file, " ");
		}
		fprintf(file, "\n");
	}

	for (int i = 0; i < n_cost_l_c; i++) {
		for (int j = 0; j < n_cost_l_l; j++) {
			fprintf(file, "%.2f", cost_linii[i][j]);
			if (j < n_cost_l_l - 1)
				fprintf(file, " ");
		}
		fprintf(file, "\n");
	}

	fclose(file);
}

// Pas 1.3
misiuni *citire_misiuni()
{
	char buffer[1024];

	misiuni *head = NULL;
	misiuni *current = NULL;

	FILE *file = fopen("Pas_1/misiuni.csv", "r");

	fgets(buffer, sizeof(buffer), file);
	while (fgets(buffer, sizeof(buffer), file)) {
		buffer[strcspn(buffer, "\n")] = 0;

		misiuni *newNode = (misiuni *)malloc(sizeof(misiuni));
		newNode->next = NULL;

		char *token;
		token = strtok(buffer, ";");
		newNode->mis.start[0] = atoi(token);
		token = strtok(NULL, ";");
		newNode->mis.start[1] = atoi(token);
		token = strtok(NULL, ";");
		newNode->mis.final[0] = atoi(token);
		token = strtok(NULL, ";");
		newNode->mis.final[1] = atoi(token);
		newNode->next = head;
		head = newNode;
	}

	fclose(file);
	return head;
}

void scriere_misiuni(misiuni *head)
{
	FILE *file = fopen("Pas_1/test_1_3.csv", "w");

	fprintf(file, "Xi;Yi;Xf;Yf\n");

	while (head != NULL) {
		fprintf(file, "%d;%d;%d;%d\n", head->mis.start[0], head->mis.start[1],
			head->mis.final[0], head->mis.final[1]);
		head = head->next;
	}

	fclose(file);
}

// Pas 2.1
jucator_arbore *construire_BST(jucatori **head_coada)
{
	jucator_arbore *radacina = NULL;

	while (*head_coada != NULL) {
		jucatori *temp = *head_coada;
		jucator j = temp->juc;
		*head_coada = (*head_coada)->next;
		free(temp);

		jucator_arbore *nou = (jucator_arbore *)malloc(sizeof(jucator_arbore));
		nou->tip = 0;
		nou->juc = j;
		nou->stanga = NULL;
		nou->dreapta = NULL;

		if (radacina == NULL) {
			radacina = nou;
		} else {
			jucator_arbore *curent = radacina;
			jucator_arbore *parinte = NULL;

			while (curent != NULL) {
				parinte = curent;
				if (j.energie < curent->juc.energie) {
					curent = curent->stanga;
				} else {
					curent = curent->dreapta;
				}
			}

			if (j.energie < parinte->juc.energie) {
				parinte->stanga = nou;
			} else {
				parinte->dreapta = nou;
			}
		}
	}

	return radacina;
}

jucator_arbore *conversie_arbore_concurs(jucator_arbore *vechi)
{
	if (vechi == NULL) {
		return NULL;
	}

	jucator_arbore *st_nod = conversie_arbore_concurs(vechi->stanga);
	jucator_arbore *dr_nod = conversie_arbore_concurs(vechi->dreapta);

	jucator_arbore *copie_jucator = (jucator_arbore *)malloc(sizeof(jucator_arbore));
	copie_jucator->tip = 0;
	copie_jucator->juc = vechi->juc;
	copie_jucator->stanga = NULL;
	copie_jucator->dreapta = NULL;

	free(vechi);

	if (st_nod != NULL && dr_nod != NULL) {
		jucator_arbore *lupta1 = (jucator_arbore *)malloc(sizeof(jucator_arbore));
		lupta1->tip = 1;
		lupta1->stanga = st_nod;
		lupta1->dreapta = copie_jucator;

		jucator_arbore *lupta2 = (jucator_arbore *)malloc(sizeof(jucator_arbore));
		lupta2->tip = 1;
		lupta2->stanga = lupta1;
		lupta2->dreapta = dr_nod;

		return lupta2;
	} else if (st_nod != NULL) {
		jucator_arbore *lupta1 = (jucator_arbore *)malloc(sizeof(jucator_arbore));
		lupta1->tip = 1;
		lupta1->stanga = st_nod;
		lupta1->dreapta = copie_jucator;

		return lupta1;
	} else if (dr_nod != NULL) {
		jucator_arbore *lupta1 = (jucator_arbore *)malloc(sizeof(jucator_arbore));
		lupta1->tip = 1;
		lupta1->stanga = copie_jucator;
		lupta1->dreapta = dr_nod;

		return lupta1;
	}

	return copie_jucator;
}

void afisare_nod(jucator_arbore *nod, FILE *file)
{
	if (nod == NULL) {
		return;
	}

	if (nod->tip == 0) {
		fprintf(file, "J%d", nod->juc.id);
	} else {
		afisare_nod(nod->stanga, file);
		afisare_nod(nod->dreapta, file);
	}
}

void parcurgere_SDR(jucator_arbore *radacina, FILE *file)
{
	if (radacina == NULL) {
		return;
	}

	parcurgere_SDR(radacina->stanga, file);
	parcurgere_SDR(radacina->dreapta, file);
	afisare_nod(radacina, file);

	fprintf(file, "\n");
}

void scriere_test_2_1(jucator_arbore *radacina)
{

	FILE *file = fopen("Pas_2/test_2_1.txt", "w");

	parcurgere_SDR(radacina, file);

	fclose(file);
}

// Pas 2.2
int calcul_energie(const void *a, const void *b)
{
	jucator *j1 = *(jucator **)a;
	jucator *j2 = *(jucator **)b;

	if (j1->energie < j2->energie)
		return 1;
	if (j1->energie > j2->energie)
		return -1;
	return 0;
}

float modul_diferenta(float e1, float e2)
{
	float diff = e1 - e2;

	if (diff < 0) {
		return -diff;
	}
	return diff;
}

void lupte(jucator_arbore *root, jucator **toti_jucatorii, int *index)
{
	if (root == NULL) {
		return;
	}
	if (root->stanga == NULL && root->dreapta == NULL) {
		return;
	}

	lupte(root->stanga, toti_jucatorii, index);
	lupte(root->dreapta, toti_jucatorii, index);

	jucator j_stanga = root->stanga->juc;
	jucator j_dreapta = root->dreapta->juc;
	jucator castigator;
	jucator pierzator;

	if (j_stanga.energie >= j_dreapta.energie) {
		castigator = j_stanga;
		pierzator = j_dreapta;
	} else {
		castigator = j_dreapta;
		pierzator = j_stanga;
	}

	float max_energie;

	if (j_stanga.energie > j_dreapta.energie) {
		max_energie = j_stanga.energie;
	} else {
		max_energie = j_dreapta.energie;
	}

	castigator.energie = max_energie + modul_diferenta(j_stanga.energie, j_dreapta.energie);

	toti_jucatorii[*index] = (jucator *)malloc(sizeof(jucator));
	*(toti_jucatorii[*index]) = pierzator;
	(*index)++;

	root->juc = castigator;
}

void swap_jucatori(jucator **a, jucator **b)
{
	jucator *temp = *a;
	*a = *b;
	*b = temp;
}

int partitionare(jucator **arr, int stanga, int dreapta)
{
	int mijloc = stanga + (dreapta - stanga) / 2;

	swap_jucatori(&arr[mijloc], &arr[dreapta]);

	jucator *pivot = arr[dreapta];
	int i = stanga - 1;

	for (int j = stanga; j < dreapta; j++) {
		if (arr[j]->energie > pivot->energie) {
			i++;
			swap_jucatori(&arr[i], &arr[j]);
		}
	}

	swap_jucatori(&arr[i + 1], &arr[dreapta]);

	return i + 1;
}

void quick_sort_jucatori(jucator **arr, int stanga, int dreapta)
{
	if (stanga < dreapta) {
		int pi = partitionare(arr, stanga, dreapta);

		quick_sort_jucatori(arr, stanga, pi - 1);
		quick_sort_jucatori(arr, pi + 1, dreapta);
	}
}

jucator **scriere_pas_2_2(jucator_arbore *radacina_turneu, int numar_total_jucatori, int *k_return)
{
	jucator **jucatori_finalizati =
		(jucator **)malloc(numar_total_jucatori * sizeof(jucator *));
	int index_salvare = 0;

	lupte(radacina_turneu, jucatori_finalizati, &index_salvare);

	jucatori_finalizati[index_salvare] = (jucator *)malloc(sizeof(jucator));
	*(jucatori_finalizati[index_salvare]) = radacina_turneu->juc;

	int k = 1;
	while (k * 2 <= numar_total_jucatori) {
		k *= 2;
	}

	*k_return = k;

	quick_sort_jucatori(jucatori_finalizati, 0, numar_total_jucatori - 1);

	FILE *out = fopen("Pas_2/test_2_2.txt", "w");

	if (out != NULL) {
		for (int i = 0; i < k; i++) {
			fprintf(out, "J%d %.2f\n", jucatori_finalizati[i]->id,
				jucatori_finalizati[i]->energie);
		}
		fclose(out);
	}

	return jucatori_finalizati;
}

// Pas 3
MinHeap *creare_heap(int capacitate_initiala)
{
	MinHeap *heap = (MinHeap *)malloc(sizeof(MinHeap));
	heap->elemente = (AStarNode *)malloc(capacitate_initiala * sizeof(AStarNode));
	heap->size = 0;
	heap->capacity = capacitate_initiala;
	return heap;
}

void swap_astar_nodes(AStarNode *a, AStarNode *b)
{
	AStarNode temp = *a;
	*a = *b;
	*b = temp;
}

void push_heap(MinHeap *heap, AStarNode nod)
{
	if (heap->size >= heap->capacity) {
		heap->capacity *= 2;
		heap->elemente =
			(AStarNode *)realloc(heap->elemente, heap->capacity * sizeof(AStarNode));
	}
	heap->elemente[heap->size] = nod;
	int i = heap->size;
	heap->size++;

	while (i != 0 && heap->elemente[(i - 1) / 2].f > heap->elemente[i].f) {
		swap_astar_nodes(&heap->elemente[i], &heap->elemente[(i - 1) / 2]);
		i = (i - 1) / 2;
	}
}

AStarNode pop_heap(MinHeap *heap)
{
	AStarNode root = heap->elemente[0];
	heap->elemente[0] = heap->elemente[heap->size - 1];
	heap->size--;
	int i = 0;

	while (2 * i + 1 < heap->size) {
		int stanga = 2 * i + 1;
		int dreapta = 2 * i + 2;
		int cel_mai_mic = i;

		if (stanga < heap->size && heap->elemente[stanga].f < heap->elemente[cel_mai_mic].f)
			cel_mai_mic = stanga;
		if (dreapta < heap->size &&
		    heap->elemente[dreapta].f < heap->elemente[cel_mai_mic].f)
			cel_mai_mic = dreapta;

		if (cel_mai_mic != i) {
			swap_astar_nodes(&heap->elemente[i], &heap->elemente[cel_mai_mic]);
			i = cel_mai_mic;
		} else {
			break;
		}
	}
	return root;
}

void A_star(jucator j, misiune m, bool **matrice_valori, float **cost_linii, float **cost_coloane,
	    int rows, int cols, float min_cost, FILE *out)
{
	int xs = m.start[0], ys = m.start[1];
	int xf = m.final[0], yf = m.final[1];

	if (xs < 0 || xs >= rows || ys < 0 || ys >= cols || xf < 0 || xf >= rows || yf < 0 ||
	    yf >= cols || matrice_valori[xs][ys] == 1 || matrice_valori[xf][yf] == 1) {
		fprintf(out, "J%d: Nu s-a putut efectua misiunea\n", j.id);
		return;
	}

	float **g_score = (float **)malloc(rows * sizeof(float *));
	int **parent_x = (int **)malloc(rows * sizeof(int *));
	int **parent_y = (int **)malloc(rows * sizeof(int *));

	for (int i = 0; i < rows; i++) {
		g_score[i] = (float *)malloc(cols * sizeof(float));
		parent_x[i] = (int *)malloc(cols * sizeof(int));
		parent_y[i] = (int *)malloc(cols * sizeof(int));
		for (int k = 0; k < cols; k++) {
			g_score[i][k] = 999999.0f;
			parent_x[i][k] = -1;
			parent_y[i][k] = -1;
		}
	}

	MinHeap *heap = creare_heap(100);
	g_score[xs][ys] = 0.0f;

	AStarNode nod_start = {xs, ys, 0.0f, 0.0f};
	push_heap(heap, nod_start);

	bool gasit = false;

	int dx[] = {-1, 1, 0, 0};
	int dy[] = {0, 0, -1, 1};

	while (heap->size > 0) {
		AStarNode u = pop_heap(heap);

		if (u.x == xf && u.y == yf) {
			gasit = true;
			break;
		}

		if (u.g > g_score[u.x][u.y]) {
			continue;
		}

		for (int dir = 0; dir < 4; dir++) {
			int vx = u.x + dx[dir];
			int vy = u.y + dy[dir];

			if (vx >= 0 && vx < rows && vy >= 0 && vy < cols &&
			    matrice_valori[vx][vy] == 0) {
				float cost_pas = 0;
				if (dir == 0) {
					cost_pas = cost_coloane[u.x - 1][u.y];
				} else if (dir == 1) {
					cost_pas = cost_coloane[u.x][u.y];
				} else if (dir == 2) {
					cost_pas = cost_linii[u.x][u.y - 1];
				} else if (dir == 3) {
					cost_pas = cost_linii[u.x][u.y];
				}

				float g_curent = u.g + cost_pas;

				if (j.energie - g_curent > 0) {
					if (g_curent < g_score[vx][vy]) {
						parent_x[vx][vy] = u.x;
						parent_y[vx][vy] = u.y;
						g_score[vx][vy] = g_curent;

						float h = abs(vx - xf) + abs(vy - yf);
						float f = g_curent + min_cost * h;

						AStarNode nod_vecin = {vx, vy, f, g_curent};
						push_heap(heap, nod_vecin);
					}
				}
			}
		}
	}

	if (gasit) {
		float energie_ramasa = j.energie - g_score[xf][yf];

		int path_x[2000], path_y[2000];
		int pasi = 0;
		int cx = xf, cy = yf;

		while (cx != -1 && cy != -1) {
			path_x[pasi] = cx;
			path_y[pasi] = cy;
			pasi++;
			int px = parent_x[cx][cy];
			int py = parent_y[cx][cy];
			cx = px;
			cy = py;
		}

		fprintf(out, "J%d - %.2f:", j.id, energie_ramasa);
		for (int i = pasi - 1; i >= 0; i--) {
			fprintf(out, " [%d, %d]", path_x[i], path_y[i]);
			if (i <= pasi - 1 && i >= 1) {
				fprintf(out, " --");
			}
		}
		fprintf(out, "\n");
	} else {
		fprintf(out, "J%d: Nu s-a putut efectua misiunea\n", j.id);
	}

	for (int i = 0; i < rows; i++) {
		free(g_score[i]);
		free(parent_x[i]);
		free(parent_y[i]);
	}
	free(g_score);
	free(parent_x);
	free(parent_y);
	free(heap->elemente);
	free(heap);
}

void scriere_test_3(jucator **castigatori, int k, misiuni *stiva_misiuni, bool **matrice_valori,
		    float **cost_linii, float **cost_coloane, int n_val_c, int n_val_l,
		    int n_cost_l_c, int n_cost_l_l, int n_cost_v_c, int n_cost_v_l)
{

	FILE *out = fopen("Pas_3/test_3.txt", "w");
	if (!out)
		return;

	float min_cost = 999999.0f;
	for (int i = 0; i < n_cost_l_c; i++) {
		for (int j = 0; j < n_cost_l_l; j++) {
			if (cost_linii[i][j] < min_cost)
				min_cost = cost_linii[i][j];
		}
	}
	for (int i = 0; i < n_cost_v_c; i++) {
		for (int j = 0; j < n_cost_v_l; j++) {
			if (cost_coloane[i][j] < min_cost)
				min_cost = cost_coloane[i][j];
		}
	}

	misiuni *misiune_curenta = stiva_misiuni;

	for (int i = 0; i < k; i++) {
		A_star(*(castigatori[i]), misiune_curenta->mis, matrice_valori, cost_linii,
		       cost_coloane, n_val_c, n_val_l, min_cost, out);
		misiune_curenta = misiune_curenta->next;
	}

	fclose(out);
}

// Free
void free_arbore(jucator_arbore *root)
{
	if (root == NULL) {
		return;
	}
	free_arbore(root->stanga);
	free_arbore(root->dreapta);

	free(root);
}

void free_misiuni(misiuni *head)
{
	while (head != NULL) {
		misiuni *temp = head;
		head = head->next;
		free(temp);
	}
}

void free_matrice_float(float **matrice, int rows)
{
	if (matrice == NULL) {
		return;
	}
	for (int i = 0; i < rows; i++) {
		free(matrice[i]);
	}
	free(matrice);
}

void free_matrice_bool(bool **matrice, int rows)
{
	if (matrice == NULL)
		return;
	for (int i = 0; i < rows; i++) {
		free(matrice[i]);
	}
	free(matrice);
}

void free_castigatori(jucator **arr, int n)
{
	if (arr == NULL)
		return;

	for (int i = 0; i < n; i++) {
		if (arr[i]->prenume_nume != NULL) {
			free(arr[i]->prenume_nume);
		}
		free(arr[i]);
	}
	free(arr);
}