#include "headers/analysis.h"

void create_ordered_pops_file (popsFile* file, char new_file_name[], analysisFields* order) {
	open_pops_file(file, "rb"); // Posiciona cursor no fim do cabeçalho
	popsReg** regs = (popsReg**)calloc(file->head.nroPoPs, sizeof(popsReg*));

	// Carrega registros
	int i = 0; // Registro atual
	for (long long int pos = POPS_HEADER_SIZE, current_size; pos < file->head.proxByteOffset; pos += current_size) {
		if (!regs[i])
			regs[i] = (popsReg*)malloc(sizeof(popsReg));
		// Pula o registro se removido
		bool not_removed = pops_reg_from_disk(file, regs[i], COMPLETE);
		current_size = regs[i]->tamanhoRegistro;
		if (not_removed)
			i++;
	}
	fclose(file->file);

	// Ordena registros
	sort_by_fields((void**)regs, file->head.nroPoPs, order, POPS);

	// Cria novo arquivo e salva header
	strcpy(file->name, new_file_name);
	open_pops_file(file, "wb"); // Posiciona cursor no fim do cabeçalho
	file->head.status = '0';
	file->head.topoLista = -1;
	file->head.proxByteOffset = POPS_HEADER_SIZE;
	file->head.nroRegRem = 0;
	store_pops_header(file);

	// Salva todos os registros
	for (int i = 0; i < file->head.nroPoPs; i++) {
		// Diminui tamanhos desnecessariamente grandes
		regs[i]->tamanhoRegistro = MIN_POPS_REG_SIZE + strlen(regs[i]->nomePoPs) + strlen(regs[i]->nomePais);
		pops_reg_to_disk(file, regs[i]);
		file->head.proxByteOffset += regs[i]->tamanhoRegistro;
		free(regs[i]);
	}

	// Salva arquivo e o fecha
	file->head.status = '1';
	store_pops_header(file);
	fclose(file->file);
	free(regs);
}

// Abre arquivos
// Lê campos, vai alocando na heap
// Pelo cabeçalho, cria array de tamanho fixo com o máximo já
// Vai lendo e atribuindo; já pula os apagados, claro
// Uma vez tudo lido, mando ordenar
// Salva tudo no disco
void create_ordered_conn_file (conectaPopsFile* file, char new_file_name[], analysisFields* order) {
	open_conn_file(file, "rb"); // Posiciona cursor no fim do cabeçalho
	// assertion...
	if (file->head.nroPares != (file->head.proxRRN - file->head.nroRegRem)) {
		printf("I was told header was correct...\n");
		exit(0);
	}
	conectaPopsReg** regs = (conectaPopsReg**)calloc(file->head.nroPares, sizeof(conectaPopsReg*));

	// Carrega registros
	int i = 0; // Registro atual
	for (int rrn = 0; rrn < file->head.proxRRN; rrn++) {
		if (!regs[i])
			regs[i] = (conectaPopsReg*)malloc(sizeof(conectaPopsReg));
		// Pula o registro se removido
		bool not_removed = conn_reg_from_disk(file, regs[i]);
		if (not_removed)
			i++;
	}
	fclose(file->file);

	// Ordena registros
	sort_by_fields((void**)regs, file->head.nroPares, order, CONN);

	// Cria novo arquivo e salva header
	strcpy(file->name, new_file_name);
	open_conn_file(file, "wb"); // Posiciona cursor no fim do cabeçalho
	file->head.status = '0';
	file->head.topoPilha = -1;
	file->head.proxRRN = file->head.nroPares;
	file->head.nroRegRem = 0;
	store_conn_header(file);

	// Salva todos os registros
	for (int i = 0; i < file->head.nroPares; i++) {
		conn_reg_to_disk(file, regs[i]);
		free(regs[i]);
	}

	// Salva arquivo e o fecha
	file->head.status = '1';
	store_conn_header(file);
	fclose(file->file);
	free(regs);
}

analysisFields read_analysis_field() {
	char field[40];
	scanf("%40s", field);
	// Tomar cuidado, pois este realmente possui idPoPs como substring...
	if (strstr(field, "idPoPsConectado"))
		return ID_POPS_CONECTADO;
	if (strstr(field, "idPoPs"))
		return ID_POPS;
	if (strstr(field, "velocidade"))
		return VELOCIDADE;
	if (strstr(field, "unidadeMedida"))
		return UNIDADE_MEDIDA;
	if (strstr(field, "siglaPais"))
		return SIGLA_PAIS;
	if (strstr(field, "nomePoPs"))
		return NOME_POPS;
	if (strstr(field, "nomePais"))
		return NOME_PAIS;
	return NONE;
}

// <
bool compare_fields (void* reg1, void* reg2, analysisFields* order, fileType type) {
	int str_cmp;
	if (type == POPS) {
		popsReg* a = reg1;
		popsReg* b = reg2;
		// Loop, de forma que, se igualdade, vai para o próximo critério
		for (int i = 0; order[i] != NONE; i++) {
			switch (order[i]) {
			case ID_POPS: // Nunca é nulo
				if (a->idPoPs < b->idPoPs) return true;
				if (a->idPoPs > b->idPoPs) return false;
				break;
			case SIGLA_PAIS:
				str_cmp = strncmp(a->siglaPais, b->siglaPais, 2);
				if (str_cmp != 0 && (a->siglaPais[0] == '$' || b->siglaPais[0] == '$')) return str_cmp > 0; // Porque considera '$' antes
				if (str_cmp < 0) return true;
				if (str_cmp > 0) return false;
				break;
			case NOME_POPS:
				str_cmp = strcmp(a->nomePoPs, b->nomePoPs);
				if (str_cmp != 0 && (a->nomePoPs[0] == '\0' || b->nomePoPs[0] == '\0')) return str_cmp > 0; // Porque considera "" antes
				if (str_cmp < 0) return true;
				if (str_cmp > 0) return false;
				break;
			case NOME_PAIS:
				str_cmp = strcmp(a->nomePais, b->nomePais);
				if (str_cmp != 0 && (a->nomePais[0] == '\0' || b->nomePais[0] == '\0')) return str_cmp > 0; // Porque considera "" antes
				if (str_cmp < 0) return true;
				if (str_cmp > 0) return false;
				break;
			}
		}
	} else {
		conectaPopsReg* a = reg1;
		conectaPopsReg* b = reg2;
		// Loop, de forma que, se igualdade, vai para o próximo critério
		for (int i = 0; order[i] != NONE; i++) {
			switch (order[i]) {
			case ID_POPS: // Nunca é nulo
				if (a->idPoPs < b->idPoPs) return true;
				if (a->idPoPs > b->idPoPs) return false;
				break;
			case ID_POPS_CONECTADO: // Nunca é nulo
				if (a->idPoPsConectado < b->idPoPsConectado) return true;
				if (a->idPoPsConectado > b->idPoPsConectado) return false;
				break;
			case VELOCIDADE:
				// Porque -1 vem antes
				if (a->velocidade != b->velocidade && (a->velocidade == -1 || b->velocidade == -1)) return a->velocidade > b->velocidade;
				if (a->velocidade < b->velocidade) return true;
				if (a->velocidade > b->velocidade) return false;
				break;
			case UNIDADE_MEDIDA:
				// Porque '$' vem antes
				if (a->unidadeMedida != b->unidadeMedida && (a->unidadeMedida == '$' || b->unidadeMedida == '$')) return a->unidadeMedida > b->unidadeMedida;
				if (a->unidadeMedida < b->unidadeMedida) return true;
				if (a->unidadeMedida > b->unidadeMedida) return false;
				break;
			}
		}
	}
}

void sort_by_fields (void** registers, int n_registers, analysisFields* order, fileType type) {
	quick_sort(registers, 0, n_registers - 1, order, type);
}

void quick_sort (void** array, int begin, int end, analysisFields* order, fileType type) {
	if (begin < end) {
		int p = quick_sort_partition(array, begin, end, order, type);
		quick_sort(array, begin, p-1, order, type);
		quick_sort(array, p+1  , end, order, type);
	}
}

int quick_sort_partition (void** array, int begin, int end, analysisFields* order, fileType type) {
	// Define pivot = meio
	int mid = begin + (end - begin) / 2;
	void* pivot =  array[mid]; 
	array[mid] = array[begin];

    // Define cursores
	int left = begin+1;
	int right = end;
    // Move cursores até achar um elemento errado em cada extremidade
    // Uma vez acha, os troca e procura os pŕoximos até que esteja separado em:
    // Menores que pivô | pivô | maiores que pivô
	while (left <= right) {
        while (left <= end && compare_fields(array[left], pivot, order, type))
			left++;
        while (right > begin && compare_fields(pivot, array[right], order, type))
			right--;
        if (left <= right) {
			void* swap = array[left];
			array[left++] = array[right];
			array[right--] = swap;
        }
    }
    // Reordena últimos valores e retorna posição do pivô
	array[begin] = array[right];
	array[right] = pivot;
	return right;
}
